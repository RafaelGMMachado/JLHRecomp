#!/usr/bin/env python3
"""Compile and place approved C candidates in their original ordered text sections."""
from __future__ import annotations

import argparse
import hashlib
import importlib.util
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time
import uuid
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tool_paths  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("probe_compile", ROOT / "decomp/tools/probe_compile.py")
probe = importlib.util.module_from_spec(spec)
assert spec and spec.loader
sys.modules[spec.name] = probe
spec.loader.exec_module(probe)

jt_spec = importlib.util.spec_from_file_location("jump_tables", ROOT / "decomp/tools/jump_tables.py")
jt = importlib.util.module_from_spec(jt_spec)
assert jt_spec and jt_spec.loader
sys.modules[jt_spec.name] = jt
jt_spec.loader.exec_module(jt)

# rodata do splat onde ficam as tabelas de saltos do jogo (lida, nunca editada)
RODATA_ASM = ROOT / "decomp/asm/data/cod/2C8200.rodata.s"
JTBL_MANIFEST = "jump_tables.json"
CACHE_MAGIC = b"JLHCACHE1\n"
CACHE_PARTS = ("o", "s", "section.s")


# ------------------------------------------------------------------ fontes de terceiros
# Linha de functions.tsv com fonte "caminho/arquivo.c::símbolo": o arquivo (sem edição) é compilado
# inteiro uma vez e só o trecho do símbolo pedido entra no build, com o nome que o jogo usa.
THIRD_PARTY_SEP = "::"
THIRD_PARTY_FLAGS = "-O2 -G0"  # libc do jogo; function_flags.tsv ainda pode excetuar uma função
SHIM_DIR = ROOT / "third_party/newlib-1.8.2-shim"
NEWLIB_MAP = ROOT / "decomp/config/newlib_map.tsv"
_UNIT_LOCKS: dict = {}
_UNIT_GUARD = threading.Lock()


def split_source(src_name: str) -> tuple[str, str | None]:
    path, sep, symbol = src_name.partition(THIRD_PARTY_SEP)
    return path, symbol if sep else None


def load_newlib_map(path: Path = NEWLIB_MAP) -> dict:
    """{símbolo do newlib: (endereço, nome no jogo)}; arquivo ausente = mapa vazio."""
    out: dict = {}
    if not path.is_file():
        return out
    for line_no, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        cols = line.split()
        if len(cols) != 3 or cols[0] in out:
            raise SystemExit(f"{path}:{line_no}: esperado símbolo (único), endereço, nome no jogo")
        out[cols[0]] = (int(cols[1], 0), cols[2])
    return out


def include_dirs(source: Path, shim: Path = SHIM_DIR) -> list[Path]:
    libc = next((p for p in source.resolve().parents if p.name == "libc"), None)
    dirs = [libc / "include"] if libc else []
    return dirs + [source.resolve().parent, shim]


def include_args(source: Path, shim: Path = SHIM_DIR) -> list[str]:
    # o driver SN predefine __LONG_MAX__ mas não __INT_MAX__, que os headers do newlib usam
    return ["-nostdinc", "-D__INT_MAX__=2147483647"] + [f"-I{d}" for d in include_dirs(source, shim)]


_SYMBOL_TOKEN = re.compile(r'"[^"\n]*"|(?<![\w.$%])[A-Za-z_][\w.$]*')


def extract_function(asm_text: str, symbol: str, rename: dict, section: str) -> str:
    """Recorta `.ent símbolo` .. `.end símbolo` do assembly do arquivo inteiro para a seção `section`,
    trocando os nomes pelos do jogo. ValueError se o trecho precisa de dado que só existe no objeto."""
    lines = asm_text.splitlines()

    def find(directive: str):
        pattern = re.compile(rf"^\s*\.{directive}\s+{re.escape(symbol)}\s*$")
        return next((i for i, line in enumerate(lines) if pattern.match(line)), None)

    first, last = find("ent"), find("end")
    if first is None or last is None or last < first:
        raise ValueError(f"símbolo ausente no assembly: {symbol}")
    body = [line if '"' in line else line.split("#", 1)[0].rstrip() for line in lines[first:last + 1]]
    for line in body:
        if re.match(r"^\s*\.(rdata|data|sdata|bss|sbss|section|lcomm|comm)\b", line):
            raise ValueError(f"{symbol}: depende de dado próprio do objeto ({line.strip()})")
    defined = {m.group(1) for line in body if (m := re.match(r"^\s*(\$[\w.$]+):", line))}
    for line in body:
        for label in re.findall(r"\$L[A-Za-z]*\d+", line):
            if label not in defined:
                raise ValueError(f"{symbol}: depende de dado próprio do objeto (rótulo {label})")

    def swap(match):
        token = match.group(0)
        return token if token.startswith('"') else rename.get(token, token)

    head = [f'.section {section}, "ax",@progbits', f"\t.globl\t{rename.get(symbol, symbol)}"]
    return "\n".join(head + [_fold_offsets(_SYMBOL_TOKEN.sub(swap, line)) for line in body]) + "\n"


def _fold_offsets(line: str) -> str:
    """Nome do jogo pode ser "rótulo-1" (o splat rotulou o meio do objeto). O ps2eeas não aceita
    "rótulo-1+1" dentro de %hi/%lo: soma os deslocamentos."""
    def fold(match):
        total = sum(int(n) for n in re.findall(r"[+-]\d+", match.group(2)))
        return match.group(1) + (f"{total:+d}" if total else "")

    return re.sub(r"\b([A-Za-z_][\w.$]*)((?:[+-]\d+){2,})(?=\))", fold, line)


def compile_unit(compiler: dict, source: Path, flags: str, work: Path) -> str:
    """Assembly do arquivo inteiro, compilado uma única vez por (arquivo, flags) neste processo."""
    tag = _sha(f"{source.resolve()}\n{flags}".encode())[:16]
    s_path = work / "units" / f"{source.stem}-{tag}.s"
    with _UNIT_GUARD:
        entry = _UNIT_LOCKS.setdefault(str(s_path), [threading.Lock(), None])
    with entry[0]:
        if entry[1] is None or not s_path.is_file():
            s_path.parent.mkdir(parents=True, exist_ok=True)
            s_path.unlink(missing_ok=True)
            ok, err = probe.compile_s(compiler, source, flags, s_path, "-S", include_args(source))
            if not ok:
                raise ValueError(f"compilação de {source.name} falhou: {err}")
            entry[1] = s_path.read_text(encoding="utf-8", errors="replace")
        return entry[1]


def third_party_key(source: Path, symbol: str, rename: dict) -> str:
    """O que muda o resultado além do .c: símbolo, nomes do jogo e headers incluídos com <>."""
    parts = [symbol] + [f"{k}={v}" for k, v in sorted(rename.items())]
    for folder in include_dirs(source):
        for header in sorted(folder.rglob("*.h"), key=lambda p: p.as_posix()):
            parts.append(f"{header.relative_to(folder).as_posix()}={file_hash(header)}")
    return _sha("\n".join(parts).encode())


def build_third_party(compiler: dict, name: str, start: int, source: Path, symbol: str, flags: str,
                      work: Path, rename: dict, size: int) -> None:
    asm_text = probe.pad_short_loops(compile_unit(compiler, source, flags, work))
    text = extract_function(asm_text, symbol, {**rename, symbol: name}, f".text.code_{start:08x}")
    s_path = work / f"{name}.s"
    s_path.write_text(re.sub(r"(?m)^\s*\.align\s+\d+\s*$", "", text), encoding="utf-8")
    shutil.copyfile(s_path, work / f"{name}.section.s")
    ok, err = probe.sn_assemble(compiler["assembler"], s_path, work / f"{name}.o")
    if not ok:
        raise ValueError(f"montagem de {name} falhou: {err}")
    trim_code_section(work / f"{name}.o", start, start + size)


def rows(path: Path):
    for line_no, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        cols = line.split()
        if len(cols) != 4:
            raise SystemExit(f"{path}:{line_no}: esperado função, início, fim exclusivo, fonte")
        yield cols[0], int(cols[1], 0), int(cols[2], 0), cols[3]


# ------------------------------------------------------------------ cache de objetos
def _sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def file_hash(path: Path) -> str:
    h = hashlib.sha256()
    try:
        with open(path, "rb") as f:
            for chunk in iter(lambda: f.read(1 << 20), b""):
                h.update(chunk)
    except OSError:
        return "missing"
    return h.hexdigest()


def self_hash() -> str:
    """Hash of this tool, probe_compile.py and jump_tables.py: any change invalidates the whole cache."""
    return _sha(("relocatable_c=" + file_hash(Path(__file__)) + ";probe_compile=" + file_hash(Path(probe.__file__))
                 + ";jump_tables=" + file_hash(Path(jt.__file__))).encode())


def tool_fingerprint(compiler: dict) -> str:
    """Hash of compiler id, driver, cc1 binaries, assembler and the tool sources."""
    parts = [f"id={compiler['id']}", f"loop={compiler.get('short_loop')}", f"driver={file_hash(Path(compiler['driver']))}",
             f"as={file_hash(Path(compiler['assembler']))}", f"self={self_hash()}"]
    pkg = Path(compiler["driver"]).parent.parent
    if pkg.is_dir():
        for cc1 in sorted(pkg.rglob("cc1*"), key=lambda p: p.as_posix()):
            if cc1.is_file():
                parts.append(f"cc1:{cc1.relative_to(pkg).as_posix()}={file_hash(cc1)}")
    return _sha("\n".join(parts).encode())


_INCLUDE = re.compile(rb'^\s*#\s*include\s*"([^"]+)"', re.M)


def source_hash(source: Path, seen: set | None = None) -> str:
    """Source bytes plus (recursively) the files it #includes with quotes."""
    seen = set() if seen is None else seen
    seen.add(source.resolve())
    data = source.read_bytes()
    parts = [_sha(data)]
    for inc in _INCLUDE.findall(data):
        name = inc.decode("utf-8", "replace")
        path = (source.parent / name).resolve()
        if path in seen:
            parts.append(name + "=cycle")
        elif path.is_file():
            parts.append(name + "=" + source_hash(path, seen))
        else:
            parts.append(name + "=missing")
    return _sha("\n".join(parts).encode())


def cache_key(name: str, start: int, end: int, source: Path, flags: str, tool_key: str) -> str:
    return _sha("\n".join(["v1", name, f"{start:#x}", f"{end:#x}", flags, tool_key, source_hash(source)]).encode())


def cache_path(cache_dir: Path, key: str) -> Path:
    return cache_dir / key[:2] / f"{key}.bin"


def cache_load(cache_dir: Path, key: str):
    """Returns the stored parts, or None when absent, truncated or corrupted."""
    try:
        blob = cache_path(cache_dir, key).read_bytes()
        if not blob.startswith(CACHE_MAGIC):
            return None
        rest = blob[len(CACHE_MAGIC):]
        hlen = int.from_bytes(rest[:4], "little")
        header = json.loads(rest[4:4 + hlen].decode("utf-8"))
        body = rest[4 + hlen:]
        if header.get("key") != key or sum(header["sizes"].values()) != len(body) or _sha(body) != header["sha256"]:
            return None
        parts, pos = {}, 0
        for part in CACHE_PARTS:
            size = header["sizes"][part]
            parts[part] = body[pos:pos + size]
            pos += size
        return parts
    except (OSError, ValueError, KeyError, TypeError):
        return None


def cache_store(cache_dir: Path, key: str, parts: dict) -> None:
    """Atomic write: unique temp file in the same directory, then os.replace. Failures are non-fatal."""
    final = cache_path(cache_dir, key)
    body = b"".join(parts[p] for p in CACHE_PARTS)
    header = json.dumps({"key": key, "sizes": {p: len(parts[p]) for p in CACHE_PARTS}, "sha256": _sha(body)}).encode("utf-8")
    tmp = final.with_name(f"{final.name}.{uuid.uuid4().hex}.tmp")
    try:
        final.parent.mkdir(parents=True, exist_ok=True)
        tmp.write_bytes(CACHE_MAGIC + len(header).to_bytes(4, "little") + header + body)
        for attempt in range(5):
            try:
                os.replace(tmp, final)
                return
            except PermissionError:
                time.sleep(0.05 * (attempt + 1))
    except OSError:
        pass
    try:
        tmp.unlink()
    except OSError:
        pass


def trim_code_section(o_path: Path, start: int, end: int) -> None:
    """Drop the assembler's end-of-section padding and lower the section alignment to 4.

    A compiler `.p2align 3` (loop head) must stay: it can emit a nop inside the function. It also
    makes the assembler round the section up to 8, which would move everything after it. Only zero,
    unrelocated padding smaller than the alignment is dropped; anything else is left for check_object.
    """
    data = bytearray(o_path.read_bytes())
    sections = probe.elf_sections(bytes(data))
    index = next((i for i, s in enumerate(sections) if s["name"] == f".text.code_{start:08x}"), None)
    if index is None:
        return
    sec, size = sections[index], end - start
    excess = sec["size"] - size
    if excess > 0:
        tail = data[sec["offset"] + size: sec["offset"] + sec["size"]]
        relocated = any(int.from_bytes(data[off:off + 4], "little") >= size
                        for r in sections if r["type"] == 9 and r["info"] == index
                        for off in range(r["offset"], r["offset"] + r["size"], 8))
        if excess >= sec["align"] or any(tail) or relocated:
            return
    elif excess < 0:
        return
    header = int.from_bytes(data[32:36], "little") + index * int.from_bytes(data[46:48], "little")
    data[header + 20:header + 24] = size.to_bytes(4, "little")                       # sh_size
    data[header + 32:header + 36] = min(sec["align"], 4).to_bytes(4, "little")       # sh_addralign
    o_path.write_bytes(bytes(data))


def check_object(name: str, o_path: Path, start: int, end: int):
    body, _relocs, _real, _syms = probe.object_function(o_path, name)
    if len(body) != end - start:
        return f"{name}: tamanho compilado 0x{len(body):x} difere do original 0x{end-start:x}"
    sections = probe.elf_sections(o_path.read_bytes())
    # Only the final object has this section; the linker places its whole size, not just the symbol.
    for s in sections:
        if s["name"] == f".text.code_{start:08x}" and (s["size"] != end - start or s["align"] > 4):
            return (f"{name}: seção {s['name']} com 0x{s['size']:x} bytes e alinhamento {s['align']}; "
                    f"esperado 0x{end-start:x} bytes e alinhamento até 4 (o resto do binário se deslocaria)")
    populated = [s["name"] for s in sections if s["name"] in (".data", ".rodata", ".sdata", ".bss", ".sbss") and s["size"]]
    if populated:
        return f"{name}: objeto tem dados próprios em {', '.join(populated)}"
    return None


def use_game_tables(compiler: dict, tables, s_path: Path, o_path: Path):
    """Reassemble the C without its own jump tables, referring to the game's `jtbl_` symbols.
    Returns an error message or None."""
    try:
        before = jt.read_object(o_path, tables.name)
        s_path.write_text(jt.retarget_asm(s_path.read_text(encoding="utf-8", errors="replace"), before, tables),
                          encoding="utf-8")
        o_path.unlink()
        ok, err = probe.sn_assemble(compiler["assembler"], s_path, o_path)
        if not ok:
            return f"montagem de {tables.name} falhou: {err}"
        jt.check_retargeted(before, jt.read_object(o_path, tables.name), tables)
    except ValueError as exc:
        return str(exc)
    return None


def build_one(compiler: dict, task: tuple, flags: str, tool_key: str, work: Path, cache_dir):
    """Compile one function (or restore it from the cache). Returns (error message or None, cache hit)."""
    name, start, end, source, pre_error, *rest = task
    symbol = rest[0] if rest else None
    tables = rest[1] if len(rest) > 1 else None  # jt.Spec: o jogo usa tabela(s) de saltos aqui
    if pre_error:
        return pre_error, False
    s_path = work / f"{name}.s"
    o_path = work / f"{name}.o"
    patched_s = work / f"{name}.section.s"
    rename = {sym: game for sym, (_addr, game) in load_newlib_map().items()} if symbol else {}
    key = cache_key(name, start, end, source, flags, tool_key) if cache_dir else None
    if key and symbol:
        key = _sha((key + third_party_key(source, symbol, rename)).encode())
    if key and tables:  # as tabelas do jogo decidem se o C é aceito e o que o objeto referencia
        key = _sha((key + tables.key()).encode())
    if key:
        parts = cache_load(cache_dir, key)
        if parts is not None:
            o_path.write_bytes(parts["o"])
            s_path.write_bytes(parts["s"])
            patched_s.write_bytes(parts["section.s"])
            try:
                err = check_object(name, o_path, start, end)
            except Exception:  # unreadable object: treat the entry as missing
                err = "corrupt"
            if err is None:
                return None, True
    if symbol:
        try:
            build_third_party(compiler, name, start, source, symbol, flags, work, rename, end - start)
            err = check_object(name, o_path, start, end)
        except (ValueError, LookupError) as exc:
            err = f"{name}: {exc}"
        if err:
            return err, False
        if key:
            cache_store(cache_dir, key, {"o": o_path.read_bytes(), "s": s_path.read_bytes(),
                                         "section.s": patched_s.read_bytes()})
        return None, False
    ok, err = probe.compile_s(compiler, source, flags, s_path, "-S")
    if not ok:
        return f"compilação de {name} falhou: {err}", False
    s_path.write_text(probe.pad_short_loops(s_path.read_text(encoding="utf-8", errors="replace")), encoding="utf-8")
    ok, err = probe.sn_assemble(compiler["assembler"], s_path, o_path)
    if not ok:
        return f"montagem de {name} falhou: {err}", False
    if tables:
        err = use_game_tables(compiler, tables, s_path, o_path)
        if err:
            return err, False
    err = check_object(name, o_path, start, end)
    if err:
        return err, False
    # The exact per-function input section preserves the linker ordering and relocation.
    asm_text = s_path.read_text(encoding="utf-8", errors="replace")
    # Original function alignment is applied by the ordered linker script;
    # a compiler .align inside the new input section would add duplicate padding.
    asm_text = re.sub(r"(?m)^\s*\.align\s+\d+\s*$", "", asm_text)
    asm_text = re.sub(r"(?m)^\s*\.text\s*$", f'.section .text.code_{start:08x}, "ax",@progbits', asm_text)
    if f".section .text.code_{start:08x}" not in asm_text:
        asm_text = f'.section .text.code_{start:08x}, "ax",@progbits\n' + asm_text
    patched_s.write_text(asm_text, encoding="utf-8")
    ok, err = probe.sn_assemble(compiler["assembler"], patched_s, o_path)
    if not ok:
        return f"montagem da seção relocável de {name} falhou: {err}", False
    trim_code_section(o_path, start, end)
    err = check_object(name, o_path, start, end)
    if err:
        return err, False
    if key:
        cache_store(cache_dir, key, {"o": o_path.read_bytes(), "s": s_path.read_bytes(), "section.s": patched_s.read_bytes()})
    return None, False


def prepare(asm: Path, c_list: Path, source_root: Path, work: Path, compilers: Path, asm_only: bool,
            cache_dir=None, jobs: int = 1, stats=None, rodata: Path = RODATA_ASM) -> tuple[Path, list[Path]]:
    stats = {} if stats is None else stats
    work.mkdir(parents=True, exist_ok=True)
    candidates = list(rows(c_list))
    selected = {name: (start, end) for name, start, end, _ in candidates}
    text = asm.read_text(encoding="utf-8")
    used_tables: list = []
    if not asm_only:
        available = probe.candidates(compilers, ["sn-2.95.3-136"])
        compiler = next((c for c in available if c["id"] == "sn-2.95.3-136+loop6"), None)
        if compiler is None:
            raise SystemExit(f"toolchain fixado SN ee-gcc 2.95.3-136 + ps2eeas 1.8.19 não encontrada em {compilers}")
        exceptions = probe.load_function_flags()
        tool_key = tool_fingerprint(compiler) if cache_dir else ""
        # Body of each splat function (from its `nonmatching` line to the next one), indexed in one
        # pass: a regex search per candidate over the whole 44 MB text cost ~0.16 s each (minutes per build).
        heads = [(m.group(1), m.start()) for m in re.finditer(r"(?m)^nonmatching\s+(\S+?)\s*,", text)]
        bodies: dict[str, tuple[int, int]] = {}
        for i, (fname, pos) in enumerate(heads):
            bodies.setdefault(fname, (pos, heads[i + 1][1] if i + 1 < len(heads) else len(text)))
        tasks = []
        table_data = None  # (destinos por tabela, funções que usam cada uma); só lido se precisar
        for name, start, end, src_name in candidates:
            src_path, symbol = split_source(src_name)
            source = source_root / src_path
            pre_error = None
            tables = None
            if not source.is_file():
                pre_error = f"fonte C não encontrada: {source}"
            else:
                # Jump-table targets live inside the function's section: the C body is only accepted
                # when its tables are the game's (checked before the cache).
                span = bodies.get(name)
                if span and text.find("jtbl_", span[0], span[1]) != -1:
                    if table_data is None:
                        rodata_text = rodata.read_text(encoding="utf-8") if rodata.is_file() else ""
                        table_data = jt.table_targets(rodata_text), jt.table_users(text)
                    try:
                        tables = jt.function_spec(name, start, end, text[span[0]:span[1]], *table_data)
                    except ValueError as exc:
                        pre_error = str(exc)
                    if tables:
                        used_tables.append(tables)
                    if tables and symbol:
                        pre_error = f"{name}: jtbl_ em fonte de terceiros não é suportado"
            tasks.append((name, start, end, source, pre_error, symbol, tables))
        t0 = time.monotonic()
        with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
            results = list(pool.map(lambda t: build_one(compiler, t, exceptions.get(t[0], THIRD_PARTY_FLAGS if t[5] else probe.PINNED_FLAGS),
                                                   tool_key, work, cache_dir), tasks))
        stats["seconds"] = time.monotonic() - t0
        for err, _hit in results:  # first failure in functions.tsv order
            if err:
                raise SystemExit(err)
        stats["hits"] = sum(1 for _e, hit in results if hit)
        stats["misses"] = len(results) - stats["hits"]
        obj_paths = [work / f"{t[0]}.o" for t in tasks]
    else:
        obj_paths = []

    # The rodata step (jump_tables.py rewrite) retargets the tables of these functions.
    (work / JTBL_MANIFEST).write_text(
        jt.manifest(used_tables, [] if asm_only else [(n, s, e) for n, s, e, _src in candidates]),
        encoding="utf-8", newline="\n")

    # Keep section names and ordering in the main object, but remove bodies for C
    # entries. The linker script selects the same section from the C object.
    by_start: dict[int, str] = {}
    if not asm_only:
        for name, (start, _end) in selected.items():
            by_start.setdefault(start, name)
    lines = text.splitlines()
    out: list[str] = []
    active = False
    current = ""
    skip = False
    for line in lines:
        sec = re.match(r"\s*\.section\s+(\.text\.code_([0-9a-fA-F]{8}))", line)
        if sec:
            active = True
            current = sec.group(1)
            addr = int(sec.group(2), 16)
            skip = addr in by_start
            out.append(line)
            if skip:
                name = by_start[addr]
                out.append(f"# C_OBJECT {current} build/asm/c/{name}.o")
            continue
        if active and line.startswith(".section "):
            active = False
            skip = False
        if not skip:
            out.append(line)
    patched = work / "000000.candidates.s"
    patched.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    return patched, obj_paths


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--asm", type=Path, required=True)
    ap.add_argument("--c-list", type=Path, required=True)
    ap.add_argument("--source-root", type=Path, required=True)
    ap.add_argument("--work", type=Path, required=True)
    ap.add_argument("--compilers", type=Path, default=tool_paths.compilers_dir())
    ap.add_argument("--asm-only", action="store_true")
    ap.add_argument("--rodata", type=Path, default=RODATA_ASM, help="rodata do splat com as tabelas jtbl_")
    ap.add_argument("--cache-dir", type=Path, default=None, help="cache de objetos C (omitido = sem cache)")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1), help="compilações paralelas das faltas")
    a = ap.parse_args()
    stats: dict = {}
    try:
        patched, objs = prepare(a.asm, a.c_list, a.source_root, a.work, a.compilers, a.asm_only, a.cache_dir, a.jobs, stats,
                              a.rodata)
    except SystemExit as exc:
        if exc.code not in (None, 0):
            raise
        return int(exc.code or 0)
    shutil.copyfile(patched, a.asm)
    print(f"fontes C integrados: {0 if a.asm_only else len(objs)}; modo asm-only: {a.asm_only}")
    if stats:
        print(f"cache de C: {stats['hits']} acertos, {stats['misses']} faltas; passo de C: {stats['seconds']:.1f} s "
              f"({a.jobs} jobs; cache: {a.cache_dir or 'desligado'})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
