"""Fase 4: compila uma função de teste (C/C++) com cada compilador candidato e cada conjunto de flags e
compara com os bytes originais da função no ELF de referência.

O código de teste vem de um arquivo (--source) ou do último bloco ```c/```cpp de um Markdown
(--markdown, ex.: a resposta do agente). Cada combinação é compilada para assembly (-S), montada com o
assembler do próprio pacote e comparada palavra a palavra; campos com relocação (jal, %hi/%lo, %gp_rel, branch externo)
comparam só o opcode. Nada é gravado fora de --workdir.

Saída: tabela no stdout, JSON em --out; código 0 se alguma combinação bater exatamente.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tool_paths  # noqa: E402

PINNED_FLAGS = "-Os -G8"  # fonte única da flag fixada; as outras ferramentas usam esta constante
FALLBACK_FLAGS = ["-O2 -G8"]  # plano B, só para função sem exceção quando a flag fixada não casa
DEFAULT_FLAGS = [PINNED_FLAGS, "-O2 -G0", "-O2 -G8","-O1 -G0", "-O3 -G0", "-O2 -G0 -fno-schedule-insns2", "-O0 -G0"]
SN_VERSIONS = ["2.95.2-273a", "2.95.2-274", "2.95.3-107", "2.95.3-114", "2.95.3-136"]
SHORT_LOOP_MIN = 6  # o assembler do jogo completa laços curtos até 6 instruções (desvio + delay slot inclusos)
PINNED_COMPILER = "sn-2.95.3-136+loop6"
SQRTF_GAME_NAME = "FUN_0036e610"  # a sqrtf do jogo (alvo da chamada de reserva do sqrt.s)
SONY_VERSIONS = ["2.9-990721", "2.9-991111", "2.9-991111a", "2.9-991111-01", "2.96"]
R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_PC16 = 4, 5, 6, 7, 10
FUNCTION_FLAGS = Path(__file__).resolve().parents[1] / "config" / "function_flags.tsv"


# ----------------------------------------------------------------- flags por função
def load_function_flags(path: Path = FUNCTION_FLAGS) -> dict[str, str]:
    """{função: flags} das exceções à flag fixada; arquivo ausente = nenhuma exceção."""
    if not path.is_file():
        return {}
    out: dict[str, str] = {}
    for line_no, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        cols = [c.strip() for c in line.split("	")]
        if len(cols) != 2 or not all(cols):
            raise SystemExit(f"{path}:{line_no}: esperado função<TAB>flags")
        if cols[0] in out:
            raise SystemExit(f"{path}:{line_no}: função repetida: {cols[0]}")
        out[cols[0]] = cols[1]
    return out


def flags_for(name: str, path: Path = FUNCTION_FLAGS) -> str:
    return load_function_flags(path).get(name, PINNED_FLAGS)


# ----------------------------------------------------------------- compiladores
def candidates(root: Path, wanted: list[str]) -> list[dict]:
    out = []
    sn = []
    for v in SN_VERSIONS:
        for base in (root, root / "ps2_compilers"):
            exe = base / f"ee-gcc{v}" / "bin" / "ee-gcc.exe"
            if exe.is_file():
                snas = [x for x in (base / f"ee-gcc{v}" / "lib").rglob("*.exe") if x.name.lower() == "ps2eeas.exe"]
                sn.append((v, exe, snas[0] if snas else None))
                break
    # Compilador de um pacote x assembler (ps2eeas) de cada pacote: separa a versão do cc1 da do assembler.
    # "+loop6": regra de laço curto do assembler do jogo emulada antes de montar com o ps2eeas 1.8.19
    # (que não completa laços); nenhuma versão disponível do ps2eeas aplica exatamente essa regra.
    for v, exe, _own in sn:
        for av, _e, snas in sn:
            if snas is None:
                continue
            cid = f"sn-{v}" if av == v else f"sn-{v}+as-{av}"
            out.append({"id": cid, "kind": "windows", "driver": str(exe), "assembler": str(snas)})
            if av == "2.95.2-273a":
                out.append({"id": f"sn-{v}+loop6", "kind": "windows", "driver": str(exe), "assembler": str(snas),
                            "short_loop": SHORT_LOOP_MIN})
    # Só consulta o WSL se algum compilador Sony (binário Linux) foi pedido: com o WSL travado, o
    # `wsl -l -q` espera o timeout de 30 s a cada chamada, mesmo quando só o SN (Windows) é usado.
    wsl = (not wanted or any("sony" in w for w in wanted)) and wsl_ready()
    for v in SONY_VERSIONS:
        drv = root / f"ee-gcc{v}" / "bin" / "ee-gcc"
        if drv.is_file():
            out.append({"id": f"sony-{v}", "kind": "wsl" if wsl else "unavailable", "driver": str(drv)})
    if wanted:
        out = [c for c in out if any(w in c["id"] for w in wanted)]
    return out


def wsl_ready() -> bool:
    """WSL instalado E com alguma distribuição (o wsl.exe existe no Windows mesmo sem distribuição)."""
    if not (shutil.which("wsl") or shutil.which("wsl.exe")):
        return False
    try:
        p = subprocess.run(["wsl", "-l", "-q"], capture_output=True, timeout=30)
    except (OSError, subprocess.TimeoutExpired):
        return False
    names = p.stdout.decode("utf-16-le", errors="ignore").replace("\x00", "").split()
    return p.returncode == 0 and bool(names)


def to_wsl(path: Path) -> str:
    p = str(Path(path).resolve()).replace("\\", "/")
    return f"/mnt/{p[0].lower()}{p[2:]}" if re.match(r"^[A-Za-z]:", p) else p


def wsl_script(driver: str, src: Path, flags: str, out: Path, mode: str, extra: list[str]) -> str:
    """Compila dentro de um diretório em /tmp: os binários Sony (32 bits) não abrem arquivos em /mnt
    ("Value too large for defined data type", inode do drvfs). Cópia, compilação e volta do resultado
    ficam na mesma chamada porque o /tmp some quando a distribuição desliga."""
    q = shlex.quote
    steps = ["set -e", "d=$(mktemp -d /tmp/jlh-cc.XXXXXX)", "trap 'rm -rf \"$d\"' EXIT", 'mkdir "$d/src"',
             f'cp {q(to_wsl(src))} "$d/src/"']
    headers = sorted(Path(src).parent.glob("*.h"))
    if headers:
        steps.append("cp " + " ".join(q(to_wsl(h)) for h in headers) + ' "$d/src/"')
    args, copies = [], 0
    for arg in extra:
        if arg.startswith("-I") and len(arg) > 2:
            steps.append(f'cp -r {q(to_wsl(Path(arg[2:])))} "$d/inc{copies}"')
            args.append(f'-I"$d/inc{copies}"')
            copies += 1
        else:
            args.append(q(arg))
    command = [q(driver), mode] + [q(f) for f in flags.split()] + args
    command += ['"$d/src/"' + q(Path(src).name), "-o", '"$d/out"']
    steps += [" ".join(command), f'cp "$d/out" {q(to_wsl(out))}']
    return "\n".join(steps)


def compile_s(cand: dict, src: Path, flags: str, out: Path, mode: str = "-S",
              extra: list[str] | None = None) -> tuple[bool, str]:
    """mode "-S": assembly (diagnóstico); "-c": objeto montado pelo assembler do PRÓPRIO pacote (o GAS
    moderno codifica 'move' como 'or'; o assembler da época usa 'daddu', como o jogo)."""
    extra = list(extra or [])
    args = [mode] + flags.split() + extra + [str(src), "-o", str(out)]
    if cand["kind"] == "windows":
        cmd = [cand["driver"]] + args
    elif cand["kind"] == "wsl":
        drv = to_wsl(Path(cand["driver"]))
        out.unlink(missing_ok=True)
        cmd = ["wsl", "--", "bash", "-c", wsl_script(drv, src, flags, out, mode, extra)]
    else:
        return False, "indisponível (binário Linux; instale o WSL)"
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=120)
    except (OSError, subprocess.TimeoutExpired) as exc:
        return False, str(exc)
    if p.returncode != 0 or not out.is_file():
        return False, (p.stderr or p.stdout or f"código {p.returncode}").strip()[-1500:]
    return True, ""


_INSN = re.compile(r"^\s+[a-z][a-z0-9.]*\b")
_LABEL = re.compile(r"^(\$?[A-Za-z_.$][\w.$]*):")


_SQRTF_CALL = re.compile(r"(?m)^([ \t]+(?:jal|j)[ \t]+)sqrtf(?=[ \t]*(?:#.*)?$)")
_SQRTF_DEFINITION = re.compile(r"(?m)^(?:sqrtf:|[ \t]*\.ent[ \t]+sqrtf[ \t]*$)")


def retarget_sqrtf(text: str) -> str:
    """O cc1 só embute `sqrt.s` (com a chamada de reserva para negativo) se a função chamada se chama
    `sqrtf`; no jogo ela é a FUN_0036e610. Troca o alvo de `jal`/`j` no assembly gerado: um alias no .s
    não troca o símbolo da relocação no ps2eeas. Assembly que define a própria `sqrtf` fica intocado."""
    if _SQRTF_DEFINITION.search(text):
        return text
    return _SQRTF_CALL.sub(rf"\g<1>{SQRTF_GAME_NAME}", text)


_FDIV = ("div.s", "sqrt.s", "rsqrt.s")
FDIV_MIN_POSITION = 2  # instruções que o jogo sempre tem entre o início do bloco e um div.s/sqrt.s
_MEMORY = re.compile(r"^(?:l|s)(?:b|bu|h|hu|w|wu|d|q|wc1|\.s|\.d)$")


def _words(mnemonic: str, operands: str) -> int:
    """Palavras que a linha vira ao montar. Na dúvida (macro) conta 2: no máximo deixa de inserir nop."""
    if mnemonic == "li":
        try:
            value = int(operands.rsplit(",", 1)[-1], 0)
        except ValueError:
            return 2
        return 1 if -0x8000 <= value <= 0xFFFF or not value & 0xFFFF else 2
    if mnemonic in ("li.s", "li.d", "mtc1", "la", "dla", "dli", "jal", "jalr"):  # mtc1: nop de hazard
        return 2
    if _MEMORY.match(mnemonic) and "(" not in operands.replace("%gp_rel(", ""):
        return 2  # endereço por símbolo: pode virar lui + acesso
    return 1


def pad_fdiv_block_start(text: str) -> str:
    """O assembler do jogo não deixa `div.s`/`sqrt.s`/`rsqrt.s` nas duas primeiras instruções de um
    bloco (depois de rótulo local ou do delay slot de um desvio) e completa com nops. Chamada não abre
    bloco, nem a entrada da função. Evidência em docs/CODEGEN_MAP.md."""
    out = []
    position = FDIV_MIN_POSITION  # instruções já emitidas no bloco atual
    noreorder = False
    for line in text.splitlines():
        code = line.split("#", 1)[0]
        parts = code.split(None, 1)
        if _LABEL.match(code):
            if code.startswith("$L"):
                position = 0
        elif parts and parts[0] == ".set":
            if parts[-1].strip() in ("reorder", "noreorder"):
                noreorder = parts[-1].strip() == "noreorder"
        elif parts and _INSN.match(code):
            mnemonic, operands = parts[0], parts[1].strip() if len(parts) > 1 else ""
            if mnemonic in _FDIV and not noreorder and position < FDIV_MIN_POSITION:
                out.extend(["\tnop"] * (FDIV_MIN_POSITION - position))
                position = FDIV_MIN_POSITION
            if mnemonic.startswith("b") and mnemonic != "break":
                position = -1 if noreorder else 0  # em noreorder a próxima linha é o delay slot
            else:
                position += _words(mnemonic, operands)
        out.append(line)
    return "\n".join(out) + "\n"


def pad_short_loops(text: str, minimum: int = SHORT_LOOP_MIN) -> str:
    """Ajustes no assembly do cc1 antes do ps2eeas, comuns a todos os caminhos de compilação: alvo da
    `sqrtf` (retarget_sqrtf), nops antes de div.s/sqrt.s (pad_fdiv_block_start) e laços curtos. Laço =
    rótulo seguido, sem outro rótulo no meio, de um desvio de volta para ele. Se o laço tem menos de
    `minimum` instruções (contando o desvio e o delay slot), insere nops antes do desvio."""
    lines = pad_fdiv_block_start(retarget_sqrtf(text)).splitlines()
    out = list(lines)
    inserts = []  # (índice antes do qual inserir, quantidade)
    for i, line in enumerate(lines):
        m = _LABEL.match(line)
        if not m:
            continue
        label, count = m.group(1), 0
        for j in range(i + 1, min(len(lines), i + 40)):
            ln = lines[j].split("#")[0]
            if _LABEL.match(ln):
                break
            if not _INSN.match(ln) or ln.strip().startswith("."):
                continue
            count += 1
            parts = ln.split()
            if parts[0].startswith("b") and parts[-1].split(",")[-1] == label:
                total = count + 1  # + delay slot
                if total < minimum:
                    k = j
                    while k > i + 1 and lines[k - 1].strip().startswith(".set"):
                        k -= 1  # antes do bloco .set noreorder do desvio
                    inserts.append((k, minimum - total))
                break
    for k, n in sorted(inserts, reverse=True):
        out[k:k] = ["\tnop"] * n
    return "\n".join(out) + "\n"


def sn_assemble(exe: str, s: Path, o: Path) -> tuple[bool, str]:
    try:
        p = subprocess.run([exe, "-o", str(o), str(s)], capture_output=True, text=True, timeout=120)
    except (OSError, subprocess.TimeoutExpired) as exc:
        return False, str(exc)
    if p.returncode != 0 or not o.is_file():
        return False, (p.stderr or p.stdout or f"código {p.returncode}").strip()[-1500:]
    return True, ""


def assemble(gas: str, s: Path, o: Path, runtime: str = "") -> tuple[bool, str]:
    env = dict(os.environ)
    extra = [str(Path(gas).parent)] + ([runtime] if runtime else [])
    env["PATH"] = os.pathsep.join(extra + [env.get("PATH", "")])
    try:
        p = subprocess.run([gas, "-march=r5900", "-EL", "-o", str(o), str(s)], capture_output=True, text=True,
                           timeout=120, env=env)
    except OSError as exc:
        return False, str(exc)
    if p.returncode != 0:
        return False, (p.stderr or p.stdout).strip()[-1500:]
    return True, ""


# ----------------------------------------------------------------- ELF
def elf_sections(d: bytes):
    shoff, = struct.unpack_from("<I", d, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 46)
    rows = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    strtab = rows[shstrndx]
    def nm(o):
        b = d[strtab[4] + o:]
        return b[:b.index(b"\0")].decode()
    return [{"name": nm(r[0]), "type": r[1], "flags": r[2], "offset": r[4], "size": r[5], "link": r[6],
             "info": r[7], "align": r[8], "entsize": r[9]} for r in rows]


def object_function(o: Path, name: str):
    """-> (bytes da função, {offset_relativo: tipo_reloc}, nome real, lista de símbolos)."""
    d = o.read_bytes()
    secs = elf_sections(d)
    symtab = next(s for s in secs if s["type"] == 2)
    strtab = secs[symtab["link"]]
    syms = []
    for i in range(symtab["size"] // 16):
        st_name, value, size, info, _other, shndx = struct.unpack_from("<IIIBBH", d, symtab["offset"] + i * 16)
        b = d[strtab["offset"] + st_name:]
        sname = b[:b.index(b"\0")].decode(errors="replace")
        # STT_FUNC, ou símbolo sem tipo numa seção executável (o ps2eeas nem sempre marca o tipo)
        if shndx < len(secs) and sname and not sname.startswith(("$", ".")) and (
                info & 0xF == 2 or (info & 0xF == 0 and secs[shndx]["flags"] & 0x4)):
            syms.append({"name": sname, "value": value, "size": size, "shndx": shndx})
    funcs = [s for s in syms if s["name"] == name] or [s for s in syms if name and name in s["name"]]
    if not funcs:
        if len(syms) == 1:
            funcs = syms
        else:
            raise LookupError(f"função '{name}' não encontrada no objeto; funções: {[s['name'] for s in syms]}")
    f = funcs[0]
    sec = secs[f["shndx"]]
    size = f["size"]
    if not size:
        later = sorted(s["value"] for s in syms if s["shndx"] == f["shndx"] and s["value"] > f["value"])
        size = (later[0] if later else sec["size"]) - f["value"]
    body = d[sec["offset"] + f["value"]: sec["offset"] + f["value"] + size]
    relocs = {}
    for r in secs:
        if r["type"] == 9 and secs[r["info"]] is sec:  # SHT_REL para esta seção
            for i in range(r["size"] // 8):
                off, info = struct.unpack_from("<II", d, r["offset"] + i * 8)
                if f["value"] <= off < f["value"] + size:
                    relocs[off - f["value"]] = info & 0xFF
    return body, relocs, f["name"], [s["name"] for s in syms]


def reference_bytes(elf: Path, start: int, end: int) -> bytes:
    return slice_elf(elf.read_bytes(), start, end)


def slice_elf(d: bytes, start: int, end: int) -> bytes:
    phoff, = struct.unpack_from("<I", d, 28)
    phentsize, phnum = struct.unpack_from("<HH", d, 42)
    for i in range(phnum):
        p_type, off, vaddr, _pa, filesz, *_ = struct.unpack_from("<8I", d, phoff + i * phentsize)
        if p_type == 1 and vaddr <= start and end <= vaddr + filesz:
            return d[off + start - vaddr: off + end - vaddr]
    raise SystemExit(f"faixa 0x{start:08x}..0x{end:08x} fora do segmento carregado")


def compare(ref: bytes, got: bytes, relocs: dict) -> dict:
    ref_words = [w for (w,) in struct.iter_unpack("<I", ref)]
    got_words = [w for (w,) in struct.iter_unpack("<I", got[:len(got) // 4 * 4])]
    while len(ref_words) > len(got_words) and ref_words and ref_words[-1] == 0:
        ref_words.pop()  # padding de alinhamento no fim da faixa
    while len(got_words) > len(ref_words) and got_words and got_words[-1] == 0:
        got_words.pop()
    diffs = []
    for i in range(max(len(ref_words), len(got_words))):
        r = ref_words[i] if i < len(ref_words) else None
        g = got_words[i] if i < len(got_words) else None
        if r is None or g is None:
            diffs.append((i * 4, r, g))
            continue
        kind = relocs.get(i * 4)
        mask = 0xFC000000 if kind == R_MIPS_26 else 0xFFFF0000 if kind in (R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_PC16) else 0xFFFFFFFF
        if (r & mask) != (g & mask):
            diffs.append((i * 4, r, g))
    return {"match": not diffs, "ref_words": len(ref_words), "got_words": len(got_words), "diffs": len(diffs),
            "first": [f"+0x{o:x}: ref={'-' if r is None else f'{r:08x}'} got={'-' if g is None else f'{g:08x}'}"
                      for o, r, g in diffs[:12]]}


def try_flags(cand: dict, src: Path, name: str, ref: bytes, flags: str, workdir: Path):
    """Compila `src` com um compilador/flags e compara com `ref` -> (linha, comparação ou None, assembly)."""
    tag = re.sub(r"[^A-Za-z0-9]+", "_", f"{cand['id']}_{flags}").strip("_")
    s, o = workdir / f"{tag}.s", workdir / f"{tag}.o"
    o.unlink(missing_ok=True)
    row = {"compiler": cand["id"], "flags": flags}
    if cand.get("assembler"):
        # SN ProDG: cc1 -> ps2eeas (o assembler da SN; o GNU as.exe do pacote insere nops de
        # load delay do MIPS I que o jogo não tem).
        ok, err = compile_s(cand, src, flags, s, "-S")
        if ok and cand.get("short_loop"):
            s.write_text(pad_short_loops(s.read_text(encoding="utf-8", errors="replace"), cand["short_loop"]),
                         encoding="utf-8")
        if ok:
            ok, err = sn_assemble(cand["assembler"], s, o)
    else:
        ok, err = compile_s(cand, src, flags, o, "-c")
        if ok:
            compile_s(cand, src, flags, s, "-S")  # só para mostrar o assembly em caso de diferença
    if not ok:
        row.update(status="erro", detail=err.splitlines()[-1] if err else "")
        return row, None, s
    try:
        body, relocs, real, _ = object_function(o, name)
    except LookupError as exc:
        row.update(status="erro", detail=str(exc))
        return row, None, s
    cmp = compare(ref, body, relocs)
    row.update(status="BATE" if cmp["match"] else "difere", symbol=real, **cmp)
    return row, cmp, s


# ----------------------------------------------------------------- principal
def source_from_markdown(md: Path, workdir: Path) -> Path:
    text = md.read_text(encoding="utf-8", errors="replace")
    blocks = re.findall(r"```(c\+\+|cpp|cc|c)\s*\n(.*?)```", text, re.S | re.I)
    if not blocks:
        raise SystemExit(f"nenhum bloco ```c ou ```cpp em {md}")
    lang, code = blocks[-1]
    src = workdir / ("probe.c" if lang.lower() == "c" else "probe.cpp")
    src.write_text(code, encoding="utf-8")
    return src


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--source", type=Path)
    g.add_argument("--markdown", type=Path)
    ap.add_argument("--function", default="", help="nome (ou parte do nome mangled) da função no objeto")
    ap.add_argument("--start", required=True)
    ap.add_argument("--end", required=True, help="fim EXCLUSIVO")
    ap.add_argument("--elf", type=Path, required=True)
    ap.add_argument("--compilers", type=Path, default=tool_paths.compilers_dir())
    ap.add_argument("--gas", default=str(tool_paths.gas_path()))
    ap.add_argument("--runtime", default=str(tool_paths.runtime_dir()), help="DLLs do GAS (MINGW32)")
    ap.add_argument("--only", default=PINNED_COMPILER, help="filtra candidatos (padrão: toolchain fixado; use '' para todos)")
    ap.add_argument("--flags", help="conjuntos separados por ';' (padrão: " + PINNED_FLAGS
                    + ", ou a exceção de --function em decomp/config/function_flags.tsv)")
    ap.add_argument("--no-fallback", action="store_true",
                    help="não tentar " + "; ".join(FALLBACK_FLAGS) + " quando a flag fixada não casar")
    ap.add_argument("--workdir", type=Path, required=True)
    ap.add_argument("--out", type=Path)
    a = ap.parse_args(argv)

    a.workdir.mkdir(parents=True, exist_ok=True)
    src = a.source if a.source else source_from_markdown(a.markdown, a.workdir)
    start, end = int(a.start, 16), int(a.end, 16)
    ref = reference_bytes(a.elf, start, end)
    wanted_flags = flags_for(a.function) if a.flags is None else a.flags  # --flags '' = varredura
    flagsets = [f.strip() for f in (wanted_flags.split(";") if wanted_flags else DEFAULT_FLAGS) if f.strip()]
    cands = candidates(a.compilers, [w for w in a.only.split(",") if w])
    if not cands:
        raise SystemExit(f"nenhum compilador candidato em {a.compilers}")
    results, best = [], None

    def run(flagset: list[str], track_best: bool):
        nonlocal best
        for c in cands:
            for fl in flagset:
                row, cmp, s = try_flags(c, src, a.function, ref, fl, a.workdir)
                if track_best and cmp and (best is None or cmp["diffs"] < best[1]["diffs"]):
                    best = (row, cmp, s)  # "Mais próxima" é sempre da primeira passada, nunca do plano B
                results.append(row)
                print(f"{c['id']:<22} {fl:<34} {row['status']:<7} "
                      + (f"{row.get('diffs', '')} dif. ({row.get('got_words', '?')}/{row.get('ref_words', '?')} palavras)"
                         if row["status"] != "erro" else row.get("detail", ""))[:120])

    run(flagsets, True)
    fallback = bool(a.function) and a.flags is None and not a.no_fallback and a.function not in load_function_flags()
    if fallback and not any(r["status"] == "BATE" for r in results):
        run([f for f in FALLBACK_FLAGS if f not in flagsets], False)
    matches = [r for r in results if r["status"] == "BATE"]
    print()
    if matches:
        print("BATE: " + ", ".join(f"{r['compiler']} [{r['flags']}]" for r in matches))
        print(f"FLAGS_USADAS: {matches[0]['flags']}")
    elif best:
        row, cmp, s = best
        print(f"Nenhuma combinação bateu. Mais próxima: {row['compiler']} [{row['flags']}] com {cmp['diffs']} "
              f"palavra(s) diferente(s): " + "; ".join(cmp["first"]))
        print(f"Assembly gerado: {s}")
    if a.out:
        a.out.write_text(json.dumps({"function": a.function, "start": a.start, "end": a.end, "source": str(src),
                                     "results": results, "matches": matches}, ensure_ascii=False, indent=2),
                         encoding="utf-8")
    return 0 if matches else 1


if __name__ == "__main__":
    raise SystemExit(main())
