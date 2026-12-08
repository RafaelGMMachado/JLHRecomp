#!/usr/bin/env python3
"""Catalogue byte-shape-equivalent functions from splat assembly and census."""
from __future__ import annotations

import argparse
import collections
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SYM_IN_RELOC = re.compile(r"%(hi|lo|gp_rel)\(\s*([A-Za-z_.$][\w.$]*)")
SYM_PREFIXED = re.compile(r"\b(?:D_|FUN_|func_|thunk_|jtbl_)[0-9A-Fa-f]{8}\w*")
LABEL = re.compile(r"\.L([0-9A-Fa-f]{8})\b")
INSN = re.compile(r"^\s*/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/\s+(\S+)\s*(.*)$")
JUMPS = {"jal", "j"}


def parse_functions(text: str) -> dict[str, list[tuple[int, str, str]]]:
    funcs: dict[str, list[tuple[int, str, str]]] = {}
    current = None
    for line in text.splitlines():
        m = re.match(r"^nonmatching\s+(\w+)\s*,", line)
        if m:
            current = m.group(1)
            funcs.setdefault(current, [])
        elif re.match(r"^endlabel\s+\w+\s*$", line):
            current = None  # bytes after endlabel (orphan fragments) are not part of the function
        elif current is not None:
            m = INSN.match(line)
            if m:
                args = re.sub(r"/\*.*?\*/", "", m.group(3)).strip()
                funcs[current].append((int(m.group(1), 16), m.group(2), args))
    return funcs


def shape(insns: list[tuple[int, str, str]]) -> tuple[list[tuple[str, str]], list[str]]:
    """Mirror the independent propagation gate's symbol and branch normalization."""
    if not insns:
        return [], []
    start = insns[0][0]
    out, syms = [], []

    def take(m: re.Match) -> str:
        syms.append(m.group(2) if m.re is SYM_IN_RELOC else m.group(0))
        return f"%{m.group(1)}(@" if m.re is SYM_IN_RELOC else "@"

    for _addr, op, args in insns:
        args = LABEL.sub(lambda m: f"L+{int(m.group(1), 16) - start:X}", args)
        args = SYM_IN_RELOC.sub(take, args)
        if op in JUMPS and re.fullmatch(r"[A-Za-z_.$][\w.$]*", args):
            syms.append(args)
            args = "@"
        else:
            args = SYM_PREFIXED.sub(take, args)
        out.append((op, args))
    return out, syms


def read_census(path: Path) -> dict[str, dict]:
    data = json.loads(path.read_text(encoding="utf-8"))
    return {f["name"]: f for f in data["functions"]}


def catalog(asm: Path, census: Path) -> list[dict]:
    funcs = parse_functions(asm.read_text(encoding="utf-8", errors="replace"))
    records = read_census(census)
    groups: dict[str, list[dict]] = collections.defaultdict(list)
    for name, insns in funcs.items():
        if not insns or name not in records:
            continue
        normalized, symbols = shape(insns)
        if any(s.startswith("jtbl_") for s in symbols):
            continue
        rec = records[name]
        # Shape length and census byte size must agree; reject incomplete asm ranges.
        if len(insns) * 4 != rec["size"]:
            continue
        key = json.dumps(normalized, separators=(",", ":"))
        groups[key].append({"name": name, "start": rec["start"], "size": rec["size"],
                            "origin": rec["origin"], "symbols": symbols})
    families = [members for members in groups.values() if len(members) > 1]
    families.sort(key=lambda ms: (int(ms[0]["start"], 0), -len(ms), ms[0]["name"]))
    return [{"id": f"twin-{i:04d}", "size": members[0]["size"], "copies": len(members),
             "members": sorted(members, key=lambda m: int(m["start"], 0))}
            for i, members in enumerate(families, 1)]


def markdown(families: list[dict]) -> str:
    counts = collections.Counter()
    bytes_by_origin = collections.Counter()
    copies = sum(f["copies"] for f in families)
    for family in families:
        for m in family["members"]:
            counts[m["origin"]] += 1
            bytes_by_origin[m["origin"]] += m["size"]
    out = ["# Gêmeas de funções", "", f"- Famílias: {len(families)}; cópias: {copies}; funções em famílias: {copies}.",
           "- Bytes cobertos por origem (conta cada cópia): " + "; ".join(
               f"{k}: {counts[k]} cópias / {bytes_by_origin[k]} bytes" for k in sorted(counts)), "",
           "## Maiores famílias", "", "| Família | Tamanho | Cópias | Membros |", "|---|---:|---:|---|"]
    for f in sorted(families, key=lambda x: (-x["copies"], x["members"][0]["name"]))[:30]:
        names = ", ".join(m["name"] for m in f["members"][:8])
        if f["copies"] > 8:
            names += ", …"
        out.append(f"| {f['id']} | 0x{f['size']:X} | {f['copies']} | {names} |")
    return "\n".join(out) + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--asm", type=Path, default=ROOT / "decomp/asm/cod/000000.s")
    ap.add_argument("--census", type=Path, default=ROOT / "docs/census/functions.json")
    ap.add_argument("--json", type=Path, default=ROOT / "docs/census/twins.json")
    ap.add_argument("--markdown", type=Path, default=ROOT / "docs/TWINS.md")
    a = ap.parse_args()
    families = catalog(a.asm, a.census)
    a.json.parent.mkdir(parents=True, exist_ok=True)
    a.json.write_text(json.dumps({"families": families}, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    a.markdown.write_text(markdown(families), encoding="utf-8")
    print(f"famílias={len(families)} cópias={sum(f['copies'] for f in families)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
