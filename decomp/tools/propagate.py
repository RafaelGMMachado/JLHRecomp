#!/usr/bin/env python3
"""Mechanically propagate a hand-matched C source to assembly twins."""
from __future__ import annotations

import argparse
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("find_twins", ROOT / "decomp/tools/find_twins.py")
twins = importlib.util.module_from_spec(spec)
assert spec and spec.loader
sys.modules[spec.name] = twins
spec.loader.exec_module(twins)


def read_rows(path: Path, expected: int):
    rows = []
    for raw in path.read_text(encoding="utf-8-sig").splitlines():
        line = raw.split("#", 1)[0].strip()
        if line:
            cols = line.split()
            if len(cols) != expected:
                raise SystemExit(f"{path}: esperado {expected} coluna(s)")
            rows.append(cols)
    return rows


def symbol_mapping(src: dict, dest: dict) -> dict[str, str]:
    mapping = {src["name"]: dest["name"]}
    reverse = {dest["name"]: src["name"]}
    if len(src["symbols"]) != len(dest["symbols"]):
        raise ValueError("listas de símbolos têm comprimentos diferentes")
    for s, d in zip(src["symbols"], dest["symbols"]):
        if mapping.get(s, d) != d:
            raise ValueError(f"troca inconsistente: {s} vira {mapping[s]} e {d}")
        if reverse.get(d, s) != s:
            raise ValueError(f"troca não injetiva: {d} vem de {reverse[d]} e {s}")
        mapping[s] = d
        reverse[d] = s
    if any(s.startswith("jtbl_") for s in src["symbols"] + dest["symbols"]):
        raise ValueError("usa tabela de saltos jtbl_, fora do escopo")
    return mapping


def substitute(text: str, mapping: dict[str, str]) -> str:
    pat = re.compile(r"\b(" + "|".join(re.escape(k) for k in sorted(mapping, key=len, reverse=True)) + r")\b")
    return pat.sub(lambda m: mapping[m.group(1)], text)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("origin")
    mode = ap.add_mutually_exclusive_group(required=True)
    mode.add_argument("--dest", nargs="+")
    mode.add_argument("--all", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--asm", type=Path, default=ROOT / "decomp/asm/cod/000000.s")
    ap.add_argument("--census", type=Path, default=ROOT / "docs/census/functions.json")
    ap.add_argument("--c-list", type=Path, default=ROOT / "decomp/src/functions.tsv")
    ap.add_argument("--propagation", type=Path, default=ROOT / "decomp/src/propagation.tsv")
    ap.add_argument("--source-root", type=Path, default=ROOT / "decomp/src")
    a = ap.parse_args()

    families = twins.catalog(a.asm, a.census)
    family = next((f for f in families if any(m["name"] == a.origin for m in f["members"])), None)
    if family is None:
        raise SystemExit(f"{a.origin}: não pertence a uma família de gêmeas catalogada")
    rows = read_rows(a.c_list, 4)
    listed = {r[0]: r for r in rows}
    propagation = read_rows(a.propagation, 2) if a.propagation.exists() else []
    propagated = {r[0] for r in propagation}
    if a.origin not in listed:
        raise SystemExit(f"{a.origin}: origem precisa estar em decomp/src/functions.tsv")
    if a.origin in propagated:
        raise SystemExit(f"{a.origin}: origem já é destino propagado; use a raiz casada à mão")
    members = {m["name"]: m for m in family["members"]}
    destinations = [n for n in members if n != a.origin] if a.all else a.dest
    if not destinations:
        raise SystemExit("família sem destinos")

    source_path = a.source_root / listed[a.origin][3]
    if not source_path.is_file():
        raise SystemExit(f"fonte da origem não existe: {source_path}")
    plans = []
    for dest_name in destinations:
        if dest_name not in members:
            raise SystemExit(f"{dest_name}: não é gêmea de {a.origin}")
        if dest_name == a.origin:
            raise SystemExit("a origem não pode ser destino")
        if dest_name in listed:
            raise SystemExit(f"{dest_name}: destino já está em C")
        if dest_name in propagated:
            raise SystemExit(f"{dest_name}: destino já consta em propagation.tsv")
        src_member, dest_member = members[a.origin], members[dest_name]
        try:
            mapping = symbol_mapping(src_member, dest_member)
        except ValueError as exc:
            raise SystemExit(f"{dest_name}: {exc}")
        dest_source = f"{dest_name}.c"
        content = substitute(source_path.read_text(encoding="utf-8"), mapping)
        plans.append((dest_name, dest_member, dest_source, content, mapping))

    for name, member, _source, _content, mapping in plans:
        print(f"{a.origin} -> {name} (0x{member['size']:X} bytes; {len(mapping)} símbolos)")
    if a.dry_run:
        print(f"dry-run: {len(plans)} destino(s); nenhum arquivo alterado")
        return 0

    # All validation happens before the first write.
    a.source_root.mkdir(parents=True, exist_ok=True)
    for name, member, source_name, content, _mapping in plans:
        (a.source_root / source_name).write_text(content, encoding="utf-8", newline="\n")
        rows.append([name, member["start"], hex(int(member["start"], 0) + member["size"]), source_name])
        propagation.append([name, a.origin])
    a.c_list.write_text("".join("\t".join(r) + "\n" for r in rows), encoding="utf-8", newline="\n")
    if not a.propagation.exists():
        a.propagation.write_text("# destino\torigem\n", encoding="utf-8", newline="\n")
    with a.propagation.open("a", encoding="utf-8", newline="\n") as f:
        for name, *_ in plans:
            f.write(f"{name}\t{a.origin}\n")
    proc = subprocess.run([sys.executable, str(ROOT / "decomp/tools/census.py")], cwd=ROOT)
    if proc.returncode:
        raise SystemExit(proc.returncode)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
