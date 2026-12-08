#!/usr/bin/env python3
"""Build a reviewable function census from splat assembly and region evidence."""
from __future__ import annotations

import argparse
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TEXT_START, TEXT_END = 0x00100000, 0x0039FFD8
FUN = re.compile(r"^nonmatching\s+(\w+)\s*,\s*(0x[0-9a-fA-F]+)\s*$", re.M)


def read_regions(path: Path):
    regions = []
    for line_no, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        if "#" in raw:
            continue
        raw = raw.replace("\ufeff", "").lstrip("?")
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        cols = line.split("\t")
        if len(cols) != 4:
            raise SystemExit(f"{path}:{line_no}: esperado início, fim, origem e evidência separados por TAB")
        start, end = int(cols[0], 0), int(cols[1], 0)
        if start >= end:
            raise SystemExit(f"{path}:{line_no}: faixa inválida")
        regions.append((start, end, cols[2], cols[3]))
    return regions


def read_dead_code(path: Path):
    """Read the reviewed dead-code list: address, size and note separated by TAB.

    Each entry is a run of instructions that splat once labelled as a function but
    that is an orphan leftover between functions (not reached by any branch, jump,
    call or pointer). The bytes stay in the build; the census reports them as a
    `dead_code` gap instead of a function.
    """
    if not path.is_file():
        return []
    entries = []
    for line_no, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        if not raw.strip() or raw.lstrip().startswith("#"):
            continue
        cols = raw.split("\t")
        if len(cols) != 3 or not cols[2].strip():
            raise SystemExit(f"{path}:{line_no}: esperado endereço, tamanho e nota separados por TAB")
        start, size = int(cols[0], 0), int(cols[1], 0)
        if size <= 0 or start % 4 or size % 4:
            raise SystemExit(f"{path}:{line_no}: faixa de dead_code inválida")
        entries.append((start, size, cols[2].strip()))
    entries.sort()
    for (s0, z0, _), (s1, _z1, _) in zip(entries, entries[1:]):
        if s0 + z0 > s1:
            raise SystemExit(f"{path}: entradas de dead_code sobrepostas em 0x{s1:08x}")
    return entries


def split_gap(start: int, end: int, dead_code, used: set):
    """Split the gap [start, end) into dead_code pieces and zero padding pieces."""
    pieces, cursor = [], start
    for d_start, d_size, note in dead_code:
        d_end = d_start + d_size
        if d_end <= start or d_start >= end:
            continue
        if d_start < start or d_end > end:
            raise SystemExit(f"dead_code 0x{d_start:08x}+0x{d_size:x} cruza fronteira de função")
        if d_start > cursor:
            pieces.append({"start": f"0x{cursor:08x}", "size": d_start - cursor, "kind": "padding",
                           "note": "lacuna entre funções; bytes validados pelo check_census.py"})
        pieces.append({"start": f"0x{d_start:08x}", "size": d_size, "kind": "dead_code", "note": note})
        used.add(d_start)
        cursor = d_end
    if end > cursor:
        pieces.append({"start": f"0x{cursor:08x}", "size": end - cursor, "kind": "padding",
                       "note": "lacuna entre funções; bytes validados pelo check_census.py"})
    return pieces


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--asm", type=Path, default=ROOT / "decomp/asm/cod/000000.s")
    ap.add_argument("--regions", type=Path, default=ROOT / "docs/census/regions.tsv")
    ap.add_argument("--c-list", type=Path, default=ROOT / "decomp/src/functions.tsv")
    ap.add_argument("--symbols", type=Path, default=ROOT / "decomp/config/symbol_addrs.txt")
    ap.add_argument("--dead-code", type=Path, default=ROOT / "docs/census/dead_code.tsv")
    ap.add_argument("--json", type=Path, default=ROOT / "docs/census/functions.json")
    ap.add_argument("--markdown", type=Path, default=ROOT / "docs/FUNCTION_CENSUS.md")
    a = ap.parse_args()
    regions = read_regions(a.regions)
    c_list = {}
    for raw in a.c_list.read_text(encoding="utf-8-sig").splitlines():
        line = raw.split("#", 1)[0].strip()
        if line:
            cols = line.split()
            if len(cols) < 4 or not cols[0].startswith(("FUN_", "func_", "thunk_")):
                continue
            name, start, end, *_ = cols
            c_list[name] = (int(start, 0), int(end, 0))
    funcs = []
    asm_text = a.asm.read_text(encoding="utf-8", errors="replace")
    label_positions = {m.group(1): m.end() for m in re.finditer(r"^glabel\s+(\w+)\s*$", asm_text, re.M)}
    for name, size_s in FUN.findall(asm_text):
        if name not in label_positions:
            raise SystemExit(f"nonmatching sem glabel: {name}")
        # splat prints the address in the instruction comment immediately after glabel.
        tail = asm_text[label_positions[name]:label_positions[name] + 250]
        addr = re.search(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s", tail)
        if not addr:
            raise SystemExit(f"não foi possível obter endereço: {name}")
        start, size = int(addr.group(1), 16), int(size_s, 16)
        hits = [r for r in regions if r[0] <= start and start + size <= r[1]]
        if len(hits) > 1:
            raise SystemExit(f"faixas de origem sobrepostas em {name}")
        origin, evidence = (hits[0][2], hits[0][3]) if hits else ("unknown", "")
        if origin != "unknown" and not evidence:
            raise SystemExit(f"faixa sem evidência: {name}")
        if name in c_list:
            if c_list[name] != (start, start + size):
                raise SystemExit(f"lista C não confere com splat: {name}")
        funcs.append({"name": name, "start": f"0x{start:08x}", "size": size, "origin": origin,
                      "evidence": evidence, "status": "c" if name in c_list else "asm"})
    funcs.sort(key=lambda f: int(f["start"], 0))
    dead_code = read_dead_code(a.dead_code)
    used_dead: set = set()
    gaps, cursor = [], TEXT_START
    for f in funcs:
        start, size = int(f["start"], 0), f["size"]
        if start < cursor:
            raise SystemExit(f"sobreposição: {f['name']} em 0x{start:08x}")
        if start > cursor:
            gaps.extend(split_gap(cursor, start, dead_code, used_dead))
        cursor = start + size
    if cursor < TEXT_END:
        tail = split_gap(cursor, TEXT_END, dead_code, used_dead)
        if tail and tail[-1]["kind"] == "padding":
            tail[-1]["note"] = "lacuna final do .text; bytes validados pelo check_census.py"
        gaps.extend(tail)
    missing = [d for d in dead_code if d[0] not in used_dead]
    if missing:
        # A listed dead-code range is inside a function: most likely the splat output was
        # regenerated and the orphan got its function labels back.
        raise SystemExit("dead_code dentro de função (rótulos do splat recriados?): " +
                         ", ".join(f"0x{d[0]:08x}" for d in missing))
    if cursor > TEXT_END or funcs[0]["start"] != f"0x{TEXT_START:08x}":
        raise SystemExit("funções fora dos limites esperados do .text")
    census = {"text_start": f"0x{TEXT_START:08x}", "text_end": f"0x{TEXT_END:08x}",
              "functions": funcs, "gaps": gaps}
    a.json.parent.mkdir(parents=True, exist_ok=True)
    a.json.write_text(json.dumps(census, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")

    splat_by_addr = {int(f["start"], 0): f["name"] for f in funcs}
    ghidra = {}
    for name, addr in re.findall(r"^(\S+)\s*=\s*(0x[0-9A-Fa-f]+);\s*//\s*type:func", a.symbols.read_text(encoding="utf-8"), re.M):
        ghidra[int(addr, 0)] = name
    common = set(splat_by_addr) & set(ghidra)
    only_splat, only_ghidra = set(splat_by_addr) - set(ghidra), set(ghidra) - set(splat_by_addr)
    by_origin = Counter()
    bytes_by_origin = Counter()
    by_status = Counter()
    bytes_by_status = Counter()
    for function in funcs:
        by_origin[function["origin"]] += 1
        bytes_by_origin[function["origin"]] += function["size"]
        by_status[function["status"]] += 1
        bytes_by_status[function["status"]] += function["size"]
    origin_summary = "; ".join(
        f"{origin} {by_origin[origin]} ({bytes_by_origin[origin]} bytes)"
        for origin in ("game", "sdk", "cxx_runtime", "libc", "middleware", "unknown")
        if by_origin[origin]
    )
    summary = ["# Censo de funções", "", f"- `.text`: `0x{TEXT_START:08X}..0x{TEXT_END:08X}` (fim exclusivo).",
               f"- Funções no splat: {len(funcs)}; lacunas: {len(gaps)}.",
               f"- Origens por funções/bytes: {origin_summary}.",
               f"- Fronteiras coincidentes com Ghidra: {len(common)}; somente splat: {len(only_splat)}; somente Ghidra: {len(only_ghidra)}.",
               "- `func_` e `thunk_` são rótulos alternativos do splat; os conjuntos são comparados por endereço, não por nome.",
               "- Lacunas são `padding` (o gate confere que os bytes são zero) ou `dead_code` ({} trechos, {} bytes): "
               "instruções órfãs entre funções, listadas em `docs/census/dead_code.tsv`.".format(
                   sum(1 for g in gaps if g["kind"] == "dead_code"),
                   sum(g["size"] for g in gaps if g["kind"] == "dead_code")), "",
               "As origens não cobertas por evidência registrada em `docs/census/regions.tsv` permanecem `unknown`.", ""]
    summary.insert(4, "- Status: c {} funções / {} bytes; asm {} funções / {} bytes.".format(
        by_status["c"], bytes_by_status["c"], by_status["asm"], bytes_by_status["asm"]))
    supplement = ""
    if a.markdown.is_file():
        previous = a.markdown.read_text(encoding="utf-8")
        marker = previous.find("\n## Reviewed ranges")
        if marker >= 0:
            supplement = previous[marker:]
    a.markdown.write_text("\n".join(summary) + supplement, encoding="utf-8")
    print(f"funções={len(funcs)} lacunas={len(gaps)} coincidências={len(common)} só_splat={len(only_splat)} só_ghidra={len(only_ghidra)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
