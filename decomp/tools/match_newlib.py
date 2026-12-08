#!/usr/bin/env python3
"""Casa a libc do jogo com o fonte público do newlib 1.8.2, sem agente.

Cada .c de libc/ é compilado uma vez (SN, -O2 -G0). Uma função só é aceita se os bytes baterem com os
campos relocados mascarados, em um único endereço, E se o destino de cada relocação for o mesmo que a
referência usa. Sem --apply nada no repositório muda. O resultado é um candidato: a prova final é o
SHA-256 do build relocável.
"""
from __future__ import annotations

import argparse
import json
import os
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from decomp.tools import relocatable_c as rc  # noqa: E402
from decomp.tools import tool_paths  # noqa: E402

probe = rc.probe
LIBC_START, LIBC_END = 0x003749A0, 0x0037F1C0
OK, FAIL = "casa", "nao_casa"
LOT = "newlib-1.8.2"
SONY_MEM = (0x003749B0, 0x00375878)  # mem*/str* com MMI: acréscimo da Sony
# Rótulos que o cc1 põe no início de todo objeto: não são funções.
MARKERS = ("gcc2_compiled.", "__gnu_compiled_c", "__gnu_compiled_cplusplus")
# Arquivos que o Makefile do newlib compila mais de uma vez, com -D diferente (libc/*/Makefile.am).
_MALLOC = ("MALLOC", "FREE", "REALLOC", "CALLOC", "CFREE", "MEMALIGN", "VALLOC", "PVALLOC", "MALLINFO",
           "MALLOC_STATS", "MALLOC_USABLE_SIZE", "MALLOPT")
VARIANTS = {
    "libc/stdlib/mallocr.c": [f"-DINTERNAL_NEWLIB -DDEFINE_{name}" for name in _MALLOC],
    "libc/stdio/vfprintf.c": ["", "-DINTEGER_ONLY"],
}


def unit_flags(rel: str) -> list[str]:
    return [f"{rc.THIRD_PARTY_FLAGS} {extra}".strip() for extra in VARIANTS.get(rel, [""])]


def read_object(path: Path) -> list[dict]:
    """Funções definidas no objeto, cada uma com bytes e relocações (com o símbolo de destino)."""
    data = path.read_bytes()
    secs = probe.elf_sections(data)
    symtab = next(s for s in secs if s["type"] == 2)
    strtab = secs[symtab["link"]]
    syms = []
    for i in range(symtab["size"] // 16):
        st_name, value, size, info, _other, shndx = struct.unpack_from("<IIIBBH", data, symtab["offset"] + i * 16)
        raw = data[strtab["offset"] + st_name:]
        syms.append({"name": raw[:raw.index(b"\0")].decode(errors="replace"), "value": value, "size": size,
                     "type": info & 0xF, "shndx": shndx})

    def in_text(sym):
        return 0 < sym["shndx"] < len(secs) and bool(secs[sym["shndx"]]["flags"] & 0x4)

    funcs = [s for s in syms if in_text(s) and s["name"] and not s["name"].startswith(("$", "."))
             and s["type"] in (0, 2) and s["name"] not in MARKERS]
    out = []
    for func in sorted(funcs, key=lambda s: (s["shndx"], s["value"])):
        sec = secs[func["shndx"]]
        later = [s["value"] for s in funcs if s["shndx"] == func["shndx"] and s["value"] > func["value"]]
        size = func["size"] or (min(later) if later else sec["size"]) - func["value"]
        base = sec["offset"] + func["value"]
        relocs = []
        for rel in secs:
            if rel["type"] != 9 or secs[rel["info"]] is not sec:
                continue
            for i in range(rel["size"] // 8):
                off, info = struct.unpack_from("<II", data, rel["offset"] + i * 8)
                if not func["value"] <= off < func["value"] + size:
                    continue
                target = syms[info >> 8]
                kind = "extern" if target["shndx"] == 0 else "text" if in_text(target) else "data"
                section = target["type"] == 3
                name = secs[target["shndx"]]["name"] if section else target["name"]
                relocs.append({"off": off - func["value"], "type": info & 0xFF, "symbol": name, "kind": kind,
                               "section": section})
        out.append({"name": func["name"], "value": func["value"], "body": data[base:base + size],
                    "relocs": sorted(relocs, key=lambda r: r["off"])})
    return out


def _signed(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


def check_relocations(func: dict, ref: bytes, address: int, known: dict) -> str | None:
    """None se todo destino relocado bate com a referência; senão o motivo. known = {símbolo: endereço}."""
    got = func["body"]
    relocs = func["relocs"]

    def word(blob, off):
        return struct.unpack_from("<I", blob, off)[0]

    paired_hi = set()
    for index, r in enumerate(relocs):
        off, kind, name = r["off"], r["type"], r["symbol"]
        if off + 4 > len(ref):
            return f"relocação fora da função em +0x{off:x}"
        if r["kind"] == "data" and r["section"]:  # sem nome não há como conferir o destino
            return f"dado próprio do objeto: {name}"
        if kind == probe.R_MIPS_HI16:
            continue
        if kind == probe.R_MIPS_26:
            found = ((address + off + 4) & 0xF0000000) | ((word(ref, off) & 0x03FFFFFF) << 2)
            addend = (word(got, off) & 0x03FFFFFF) << 2
        elif kind == probe.R_MIPS_LO16:
            highs = [h for h in relocs[:index] if h["type"] == probe.R_MIPS_HI16 and h["symbol"] == name]
            if not highs:
                return f"%lo sem %hi para {name}"
            hi = highs[-1]["off"]
            paired_hi.add(hi)
            found = (((word(ref, hi) & 0xFFFF) << 16) + _signed(word(ref, off) & 0xFFFF)) & 0xFFFFFFFF
            addend = ((word(got, hi) & 0xFFFF) << 16) + _signed(word(got, off) & 0xFFFF)
        else:
            return f"relocação não verificável (tipo {kind}) para {name}"
        if r["kind"] == "text" and r["section"]:  # salto/endereço interno, relativo à seção .text
            if not func["value"] <= addend < func["value"] + len(got):
                return f"referência a função local sem nome (.text+0x{addend:x})"
            expected = address + addend - func["value"]
        elif name in known:
            expected = (known[name] + addend) & 0xFFFFFFFF
        else:
            return f"destino desconhecido: {name} (referência 0x{(found - addend) & 0xFFFFFFFF:08x})"
        if found != expected:
            return f"relocação para destino errado: {name} esperado 0x{expected:08x}, referência 0x{found:08x}"
    for r in relocs:
        if r["type"] == probe.R_MIPS_HI16 and r["off"] not in paired_hi:
            return f"%hi sem %lo para {r['symbol']}"
    return None


def match(units: list, census: list[dict], reference, newlib_map: dict) -> list[dict]:
    """units = [(arquivo, funções do objeto, assembly[, flags])]; reference(início, fim) -> bytes. Sem E/S.

    Um destino só é conhecido pelo mapa ou por uma função que passou ela mesma na verificação. As
    relocações são conferidas ANTES de julgar ambiguidade: funções de bytes iguais que chamam destinos
    diferentes (os _xxx_r de reent) se separam por elas."""
    asm_functions = {f["start"]: f for f in census
                     if f["status"] == "asm" and LIBC_START <= f["start"] < LIBC_END}
    results = []
    for source, funcs, asm_text, *extra in units:
        flags = extra[0] if extra else rc.THIRD_PARTY_FLAGS
        for func in funcs:
            row = {"symbol": func["name"], "source": source, "func": func, "asm": asm_text, "flags": flags,
                   "address": None, "game": "-", "result": FAIL, "reason": "", "places": []}
            results.append(row)
            mapped = newlib_map.get(func["name"])
            for start in ([mapped[0]] if mapped else sorted(asm_functions)):
                item = asm_functions.get(start)
                if item is None or len(func["body"]) > item["size"] + 12:
                    continue
                if probe.compare(reference(start, start + item["size"]), func["body"],
                                 {r["off"]: r["type"] for r in func["relocs"]})["match"]:
                    row["places"].append(start)
            row["byte_places"] = list(row["places"])
            if not row["places"]:
                row["reason"] = "bytes diferem no endereço do mapa" if mapped else "bytes não encontrados"
                if mapped and mapped[0] in asm_functions:
                    row["game"] = mapped[1]
    # Começa supondo todas as posicionadas e retira os endereços reprovados até estabilizar: quem depende
    # de uma função reprovada (e fora do mapa) também cai. Enquanto um destino ainda tem várias posições
    # (pode virar conhecido numa volta seguinte), quem o chama espera; só a volta final o reprova.
    strict = False
    while True:
        known = {name: address for name, (address, _game) in newlib_map.items()}
        game_names = {name: game for name, (_address, game) in newlib_map.items()}
        for row in results:
            if len(row["places"]) == 1:
                known.setdefault(row["symbol"], row["places"][0])
                game_names.setdefault(row["symbol"], asm_functions[row["places"][0]]["name"])
        pending = set() if strict else {r["symbol"] for r in results if len(r["places"]) > 1}
        changed = False
        for row in results:
            survivors = []
            for place in row["places"]:
                ref = reference(place, place + asm_functions[place]["size"])
                # a própria função pode se referenciar (recursão) mesmo com várias posições
                reason = check_relocations(row["func"], ref, place,
                                           {**known, row["symbol"]: known.get(row["symbol"], place)})
                if reason is None:
                    try:
                        rc.extract_function(row["asm"], row["symbol"], game_names, ".text.check")
                    except ValueError as exc:
                        reason = str(exc)
                waiting = reason and reason.startswith("destino desconhecido: ") and reason.split()[2] in pending
                if reason and not waiting:
                    row["reason"] = reason
                    changed = True
                else:
                    survivors.append(place)
            row["places"] = survivors
        if not changed:
            if strict:
                break
            strict = True
    claims: dict = {}
    for row in results:
        if len(row["places"]) == 1:
            row.update(address=row["places"][0], game=asm_functions[row["places"][0]]["name"], reason="")
            claims.setdefault(row["address"], []).append(row)
        elif row["places"]:
            row["reason"] = "ambíguo: " + ", ".join(f"0x{p:08x}" for p in row["places"][:6])
        elif len(row["byte_places"]) == 1:  # bytes batem, relocações não: o relatório mostra onde
            place = row["byte_places"][0]
            row.update(address=place, game=asm_functions[place]["name"])
    for address, claimed in claims.items():
        if len(claimed) == 1:
            continue
        mapped = [r for r in claimed if newlib_map.get(r["symbol"], (None,))[0] == address]
        for row in claimed:
            if len(mapped) != 1 or row is not mapped[0]:
                row["reason"] = "ambíguo: mais de um símbolo no mesmo endereço"
    for row in results:
        if row["address"] is not None and not row["reason"]:
            row.update(result=OK, size=asm_functions[row["address"]]["size"])
    return results


def load_census(path: Path) -> list[dict]:
    items = json.loads(path.read_text(encoding="utf-8"))["functions"]
    return [{"name": f["name"], "start": int(f["start"], 16), "size": f["size"], "status": f["status"]}
            for f in items]


def reopen_promoted(census: list[dict], c_list: Path) -> list[dict]:
    """Funções já promovidas a partir do newlib voltam a contar como asm: rodar de novo dá o mesmo relatório."""
    ours = {name for name, _s, _e, src in rc.rows(c_list) if rc.split_source(src)[1]}
    return [{**f, "status": "asm"} if f["name"] in ours else f for f in census]


def library_sources(newlib: Path) -> list[Path]:
    libc = newlib / "libc"
    # machine/ e sys/ são portes para outras arquiteturas e sistemas (não há porte do R5900)
    return sorted((p for p in libc.rglob("*.c") if not {"machine", "sys"} & set(p.relative_to(libc).parts)),
                  key=lambda p: p.as_posix())


def report(results: list[dict]) -> str:
    lines = ["# endereço\tnome_do_jogo\tsímbolo_newlib\tarquivo\tresultado\tmotivo"]
    for r in sorted(results, key=lambda r: (r["address"] is None, r["address"] or 0, r["source"], r["symbol"])):
        address = "-" if r["address"] is None else f"0x{r['address']:08x}"
        reason = " ".join(r["reason"].split()) or "-"
        lines.append("\t".join([address, r["game"], r["symbol"], r["source"], r["result"], reason]))
    return "\n".join(lines) + "\n"


def _append(path: Path, lines: list[str]) -> None:
    if not lines:
        return
    text = path.read_text(encoding="utf-8-sig") if path.is_file() else ""
    if text and not text.endswith("\n"):
        text += "\n"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text + "".join(line + "\n" for line in lines), encoding="utf-8", newline="\n")


def skipped_lines(results: list[dict], census: list[dict]) -> list[tuple[str, str]]:
    """(função, linha do skipped.tsv) de cada função da libc que fica em asm."""
    won = {r["address"] for r in results if r["result"] == OK}
    out = []
    for item in sorted(census, key=lambda f: f["start"]):
        start = item["start"]
        if item["status"] != "asm" or not LIBC_START <= start < LIBC_END or start in won:
            continue
        rows = [r for r in results if r["game"] == item["name"] and r["result"] == FAIL]
        # o motivo mais útil primeiro: bytes iguais com relocação reprovada antes de "bytes diferem"
        rows.sort(key=lambda r: (r["address"] is None, r["source"], r["symbol"]))
        if SONY_MEM[0] <= start < SONY_MEM[1]:
            reason, category = "mem*/str* com MMI da Sony: não vem do fonte do newlib", "asm_permanente"
        elif rows:
            reason = f"{rows[0]['symbol']}: {' '.join(rows[0]['reason'].split())}"
            category = "codegen" if "bytes" in rows[0]["reason"] else "ferramenta"
        else:
            reason, category = "nenhuma função compilada do newlib 1.8.2 reproduz os bytes", "codegen"
        out.append((item["name"], f"{item['name']}	{LOT}	{reason}	{category}"))
    return out


def apply(results: list[dict], c_list: Path, map_path: Path, skipped: Path, third_party: Path,
          flags_path: Path | None = None, census: list[dict] | None = None) -> int:
    """Promove as que casaram: linhas em functions.tsv, nomes em newlib_map.tsv, flags das variantes e,
    se `census` for dado, uma linha em skipped.tsv para cada função da libc que continua em asm."""
    listed = {name for name, _s, _e, _src in rc.rows(c_list)}
    known = rc.load_newlib_map(map_path)
    prefix = Path(os.path.relpath(third_party, c_list.parent)).as_posix()
    won = sorted((r for r in results if r["result"] == OK and r["game"] not in listed), key=lambda r: r["address"])
    names = []
    for r in won:
        if r["symbol"] in known:
            if known[r["symbol"]][0] != r["address"]:
                raise SystemExit(f"{r['symbol']}: mapa diz 0x{known[r['symbol']][0]:08x}, casou em 0x{r['address']:08x}")
        else:
            known[r["symbol"]] = (r["address"], r["game"])
            names.append(f"{r['symbol']}	0x{r['address']:08x}	{r['game']}")
    _append(c_list, [f"{r['game']}	0x{r['address']:08x}	0x{r['address'] + r['size']:08x}	"
                     f"{prefix}/{r['source']}{rc.THIRD_PARTY_SEP}{r['symbol']}" for r in won])
    _append(map_path, names)
    if flags_path:  # variante compilada com -D: o build precisa da mesma flag
        done = probe.load_function_flags(flags_path)
        _append(flags_path, [f"{r['game']}	{r['flags']}" for r in won
                             if r.get("flags", rc.THIRD_PARTY_FLAGS) != rc.THIRD_PARTY_FLAGS and r["game"] not in done])
    if census is not None:
        old = skipped.read_text(encoding="utf-8-sig") if skipped.is_file() else ""
        seen = {line.split("	")[0] for line in old.splitlines()} | listed
        _append(skipped, [line for name, line in skipped_lines(results, census) if name not in seen])
    return len(won)


def used_headers(compiler: dict, source: Path, flags: str, work: Path) -> list[Path]:
    """Headers que o pré-processador abre para este .c (cc -M)."""
    out = work / "deps.d"
    out.unlink(missing_ok=True)
    ok, err = probe.compile_s(compiler, source, flags, out, "-M", rc.include_args(source))
    if not ok:
        raise SystemExit(f"dependências de {source.name}: {err}")
    return parse_dependencies(out.read_text(encoding="utf-8", errors="replace"))


def parse_dependencies(text: str) -> list[Path]:
    """Lê a saída `alvo.o: a.c b.h \\ ...` do cc -M."""
    return [Path(token) for token in text.split() if token.endswith(".h")]


def copy_sources(results: list[dict], newlib: Path, third_party: Path, dependencies) -> list[str]:
    """Copia sem edição os .c promovidos e os headers do newlib que eles incluem.
    `dependencies(fonte, flags)` devolve os headers abertos; os de fora do newlib (shim) ficam de fora."""
    root = newlib.resolve()
    wanted = set()
    for source, flags in {(r["source"], r.get("flags", rc.THIRD_PARTY_FLAGS)) for r in results if r["result"] == OK}:
        wanted.add(root / source)
        for header in dependencies(newlib / source, flags):
            if header.resolve().is_relative_to(root):
                wanted.add(header.resolve())
    copied = []
    for path in sorted(wanted):
        rel = path.relative_to(root)
        target = third_party / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(path.read_bytes())
        copied.append(rel.as_posix())
    return copied


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--newlib", type=Path, required=True, help="pasta 'newlib' do tarball (contém libc/)")
    ap.add_argument("--elf", type=Path, required=True)
    ap.add_argument("--work", type=Path, required=True)
    ap.add_argument("--compilers", type=Path, default=tool_paths.compilers_dir())
    ap.add_argument("--census", type=Path, default=ROOT / "docs/census/functions.json")
    ap.add_argument("--map", type=Path, default=rc.NEWLIB_MAP, help="com --apply, use o padrão (o build lê dele)")
    ap.add_argument("--out", type=Path, default=None,
                    help="TSV (padrão: <work>/newlib_match.tsv; com --apply, docs/matching/newlib_match.tsv)")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--only", default="", help="com --apply: promove só arquivos que começam com estes prefixos (vírgula)")
    a = ap.parse_args(argv)
    compiler = next((c for c in probe.candidates(a.compilers, ["sn-2.95.3-136"])
                     if c["id"] == probe.PINNED_COMPILER), None)
    if compiler is None:
        raise SystemExit(f"toolchain fixado não encontrado em {a.compilers}")
    sources = library_sources(a.newlib)
    if not sources:
        raise SystemExit(f"nenhum .c em {a.newlib / 'libc'}")
    a.work.mkdir(parents=True, exist_ok=True)
    units, errors = [], []
    for source in sources:
        rel = source.relative_to(a.newlib).as_posix()
        for number, flags in enumerate(unit_flags(rel)):
            try:
                text = probe.pad_short_loops(rc.compile_unit(compiler, source, flags, a.work))
                s_path = a.work / (rel.replace("/", "_") + f".{number}.s")
                s_path.write_text(text, encoding="utf-8")
                o_path = s_path.with_suffix(".o")
                o_path.unlink(missing_ok=True)
                ok, err = probe.sn_assemble(compiler["assembler"], s_path, o_path)
                if not ok:
                    raise ValueError(err)
                units.append((rel, read_object(o_path), text, flags))
            except ValueError as exc:
                errors.append(f"{rel} [{flags}]: {(str(exc).splitlines() or ['erro'])[-1]}")
    elf = a.elf.read_bytes()
    census = reopen_promoted(load_census(a.census), ROOT / "decomp/src/functions.tsv")
    results = match(units, census, lambda s, e: probe.slice_elf(elf, s, e), rc.load_newlib_map(a.map))
    out = a.out or (ROOT / "docs/matching/newlib_match.tsv" if a.apply else a.work / "newlib_match.tsv")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(report(results), encoding="utf-8", newline="\n")
    won = [r for r in results if r["result"] == OK]
    for line in errors:
        print(f"não compilou: {line}")
    print(f"arquivos: {len(sources)} ({len(errors)} não compilaram); funções casadas: {len(won)} "
          f"({sum(r['size'] for r in won)} bytes); relatório: {out}")
    if a.apply:
        third_party = ROOT / "third_party/newlib-1.8.2"
        prefixes = tuple(x for x in a.only.split(",") if x)
        chosen = [r for r in results if not prefixes or r["source"].startswith(prefixes)]
        copy_sources(chosen, a.newlib, third_party,
                     lambda source, flags: used_headers(compiler, source, flags, a.work))
        count = apply(chosen, ROOT / "decomp/src/functions.tsv", a.map, ROOT / "docs/matching/skipped.tsv",
                      third_party, probe.FUNCTION_FLAGS,
                      None if prefixes else census)  # skipped só na passada completa
        subprocess.run([sys.executable, str(ROOT / "decomp/tools/census.py")], check=True)
        print(f"promovidas: {count}. Confira o SHA-256 do build relocável antes de aceitar.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
