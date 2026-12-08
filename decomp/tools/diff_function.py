#!/usr/bin/env python3
"""Compile one listed C source and print its instruction-level diff from splat assembly."""
from __future__ import annotations

import argparse
import functools
import importlib.util
import re
import sys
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


def function_rows(path: Path):
    for raw in path.read_text(encoding="utf-8-sig").splitlines():
        line = raw.split("#", 1)[0].strip()
        if line:
            cols = line.split()
            yield cols[0], int(cols[1], 0), int(cols[2], 0), cols[3]


@functools.lru_cache(maxsize=2)
def _asm_blocks(path: Path, _mtime_ns: int, _size: int) -> dict[str, str]:
    """Blocos `nonmatching` por nome; o assembly tem dezenas de MB e é lido uma vez por versão."""
    text = path.read_text(encoding="utf-8", errors="replace")
    starts = [m.start() for m in re.finditer(r"^nonmatching\s", text, re.M)]
    out: dict[str, str] = {}
    for begin, end in zip(starts, starts[1:] + [len(text)]):
        block = text[begin:end]
        head = re.match(r"nonmatching\s+([^\s,]+)\s*,", block)
        if head:
            out.setdefault(head.group(1), block)
    return out


def asm_block(path: Path, name: str) -> str | None:
    stat = path.stat()
    return _asm_blocks(path.resolve(), stat.st_mtime_ns, stat.st_size).get(name)


def asm_words(path: Path, name: str) -> list[int]:
    block = asm_block(path, name)
    if block is None:
        raise SystemExit(f"função {name} ausente no assembly")
    return [int.from_bytes(bytes.fromhex(x), "little") for x in re.findall(
        r"/\*\s*[0-9A-Fa-f]+\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s*\*/", block)]


def asm_reloc_symbols(path: Path, name: str) -> dict[int, str]:
    out = {}
    first = None
    for line in (asm_block(path, name) or "").splitlines():
        m = re.search(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/\s*(.*)", line)
        if not m:
            continue
        vram = int(m.group(1), 16)
        first = vram if first is None else first
        # chave = deslocamento dentro da função (o 1º campo do comentário é o offset no arquivo)
        symbol = re.search(r"%(?:hi|lo|gp_rel)\(([^)]+)\)|\bjal\s+([A-Za-z_.$][\w.$]*)", m.group(2))
        if symbol:
            out[vram - first] = symbol.group(1) or symbol.group(2)
    return out


def split_addend(symbol: str) -> tuple[str, int]:
    """'D_x + 0x1' -> ('D_x', 1). O objeto REL guarda o adendo no próprio campo da instrução."""
    m = re.fullmatch(r"\s*([A-Za-z_.$][\w.$]*)\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+)\s*", symbol)
    if not m:
        return symbol.strip(), 0
    value = int(m.group(3), 0)
    return m.group(1), -value if m.group(2) == "-" else value


def reloc_symbol_ok(expected: str | None, actual: str | None, kind: int | None, word: int | None) -> bool:
    """Mesmo símbolo; com adendo (`sym + N`), o campo REL da instrução compilada deve trazer N."""
    if expected is None:
        return True
    base, addend = split_addend(expected)
    if base != actual:
        return False
    if addend == 0:
        return True
    if word is None:
        return False
    field = word & 0xFFFF
    if kind == probe.R_MIPS_HI16:
        return field == ((addend + 0x8000) >> 16) & 0xFFFF
    if kind in (probe.R_MIPS_LO16, probe.R_MIPS_GPREL16):
        return field == addend & 0xFFFF
    return False


def object_reloc_symbols(path: Path, name: str) -> dict[int, str]:
    data = path.read_bytes()
    shoff = int.from_bytes(data[32:36], "little")
    shentsize = int.from_bytes(data[46:48], "little")
    shnum = int.from_bytes(data[48:50], "little")
    sections = [tuple(int.from_bytes(data[shoff+i*shentsize+j:shoff+i*shentsize+j+4], "little") for j in range(0, 40, 4)) for i in range(shnum)]
    symtab_i = next(i for i, s in enumerate(sections) if s[1] == 2)
    symtab = sections[symtab_i]
    strings = sections[symtab[6]]
    syms = []
    for i in range(symtab[5] // 16):
        off = symtab[4] + i * 16
        st_name = int.from_bytes(data[off:off+4], "little")
        shndx = int.from_bytes(data[off+14:off+16], "little")
        end = data.index(b"\0", strings[4] + st_name)
        syms.append((data[strings[4]+st_name:end].decode(errors="replace"), shndx))
    fn = next((i for i, (symbol, _sec) in enumerate(syms) if symbol == name), None)
    if fn is None:
        return {}
    sec = syms[fn][1]
    out = {}
    for row in sections:
        if row[1] != 9 or row[7] != sec:
            continue
        for i in range(row[5] // 8):
            off, info = (int.from_bytes(data[row[4]+i*8+j:row[4]+i*8+j+4], "little") for j in (0,4))
            out[off] = syms[info >> 8][0]
    return out


def jump_table_symbols(asm: Path, rodata: Path, name: str, start: int, end: int, s: Path, o: Path) -> dict[int, str]:
    """{deslocamento: jtbl_ do jogo} quando a tabela local do C vale pela do jogo, com a mesma
    conferência do build relocável. Vazio se a função não usa tabela; ValueError se o build recusaria."""
    block = asm_block(asm, name) or ""
    if "jtbl_" not in block:
        return {}
    users = jt.table_users(asm.read_text(encoding="utf-8", errors="replace"))
    tables = jt.function_spec(name, start, end, block, jt.table_targets(rodata.read_text(encoding="utf-8")), users)
    jt.retarget_asm(s.read_text(encoding="utf-8", errors="replace"), jt.read_object(o, name), tables)
    return dict(tables.refs)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("function")
    ap.add_argument("source", type=Path)
    ap.add_argument("--workdir", type=Path, default=Path("local-data/build/diff-function"))
    ap.add_argument("--compilers", type=Path, default=tool_paths.compilers_dir())
    ap.add_argument("--asm", type=Path, default=ROOT / "decomp/asm/cod/000000.s")
    ap.add_argument("--c-list", type=Path, default=ROOT / "decomp/src/functions.tsv")
    ap.add_argument("--rodata", type=Path, default=ROOT / "decomp/asm/data/cod/2C8200.rodata.s",
                    help="rodata do splat com as tabelas jtbl_")
    ap.add_argument("--flags", help="compara com outra flag sem mexer em function_flags.tsv "
                    "(padrão: a exceção da função ou a flag fixada)")
    a = ap.parse_args()
    row = next((r for r in function_rows(a.c_list) if r[0] == a.function), None)
    if row is None:
        raise SystemExit(f"{a.function} não está em decomp/src/functions.tsv")
    name, start, end, listed_source = row
    if a.source.name != listed_source:
        print(f"Aviso: lista aponta para {listed_source}; usando {a.source}", file=sys.stderr)
    cands = probe.candidates(a.compilers, ["sn-2.95.3-136"])
    cand = next((c for c in cands if c["id"] == "sn-2.95.3-136+loop6"), None)
    if cand is None:
        raise SystemExit(f"toolchain fixado não encontrada em {a.compilers}")
    a.workdir.mkdir(parents=True, exist_ok=True)
    s, o = a.workdir / f"{name}.s", a.workdir / f"{name}.o"
    ok, err = probe.compile_s(cand, a.source, a.flags or probe.flags_for(name), s, "-S")
    if not ok:
        raise SystemExit(f"compilação falhou: {err}")
    s.write_text(probe.pad_short_loops(s.read_text(encoding="utf-8", errors="replace")), encoding="utf-8")
    ok, err = probe.sn_assemble(cand["assembler"], s, o)
    if not ok:
        raise SystemExit(f"montagem falhou: {err}")
    got, relocs, _real, syms = probe.object_function(o, name)
    expected_relocs = asm_reloc_symbols(a.asm, name)
    actual_relocs = object_reloc_symbols(o, name)
    table_error = None
    try:
        tables = jump_table_symbols(a.asm, a.rodata, name, start, end, s, o)
    except ValueError as exc:
        tables, table_error = {}, str(exc)
    actual_relocs.update(tables)
    expected = asm_words(a.asm, name)[: (end - start) // 4]
    got_words = [int.from_bytes(got[i:i+4], "little") for i in range(0, len(got) - 3, 4)]
    print(f"{name} 0x{start:08x}..0x{end:08x}; orig={len(expected)} instruções, C={len(got_words)}")
    print("offset  assembly  C        observação")
    for i in range(max(len(expected), len(got_words))):
        e = expected[i] if i < len(expected) else None
        g = got_words[i] if i < len(got_words) else None
        kind = relocs.get(i * 4)
        mask = 0xFC000000 if kind == probe.R_MIPS_26 else 0xFFFF0000 if kind in (probe.R_MIPS_HI16, probe.R_MIPS_LO16, probe.R_MIPS_GPREL16, probe.R_MIPS_PC16) else 0xFFFFFFFF
        same = e is not None and g is not None and (e & mask) == (g & mask)
        label = "igual" if same else "DIFERE"
        if kind is not None:
            expected_symbol, actual_symbol = expected_relocs.get(i * 4), actual_relocs.get(i * 4)
            symbol_match = reloc_symbol_ok(expected_symbol, actual_symbol, kind, g)
            label += f"; reloc={kind}, símbolo={actual_symbol or '?'}"
            if expected_symbol:
                label += f" (esperado {expected_symbol}: {'igual' if symbol_match else 'difere'})"
            same = same and (expected_symbol is None or symbol_match)
            if expected_symbol and not symbol_match:
                label = label.replace("igual", "DIFERE", 1)
        print(f"+0x{i*4:04x}  {e:08x}" if e is not None else f"+0x{i*4:04x}  --------", end="  ")
        print(f"{g:08x}" if g is not None else "--------", end="  ")
        print(label)
    if tables:
        print(f"tabela de saltos: entradas do C iguais às de {', '.join(sorted(set(tables.values())))}")
    if table_error:
        print(f"tabela de saltos: DIFERE: {table_error}")
        return 1
    return 0 if len(expected) == len(got_words) and all(
        (expected[i] & (0xFC000000 if relocs.get(i*4) == probe.R_MIPS_26 else 0xFFFF0000 if relocs.get(i*4) in (5,6,7,10) else 0xFFFFFFFF)) ==
        (got_words[i] & (0xFC000000 if relocs.get(i*4) == probe.R_MIPS_26 else 0xFFFF0000 if relocs.get(i*4) in (5,6,7,10) else 0xFFFFFFFF))
        and reloc_symbol_ok(expected_relocs.get(i*4), actual_relocs.get(i*4), relocs.get(i*4), got_words[i])
        for i in range(min(len(expected), len(got_words)))) else 1


if __name__ == "__main__":
    raise SystemExit(main())
