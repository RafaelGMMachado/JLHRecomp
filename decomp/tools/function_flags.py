#!/usr/bin/env python3
"""Mantém e valida as exceções por função à flag fixada (decomp/config/function_flags.tsv).

add <função> <flags>   grava ou atualiza a linha (ordenada por endereço)
remove <função>        apaga a linha
check [--jobs N]       cada exceção precisa estar em functions.tsv, NÃO casar com a flag fixada e casar com a sua
"""
from __future__ import annotations

import argparse
import importlib.util
import json
import os
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tool_paths  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
_spec = importlib.util.spec_from_file_location("probe_compile", ROOT / "decomp/tools/probe_compile.py")
probe = importlib.util.module_from_spec(_spec)
assert _spec and _spec.loader
sys.modules[_spec.name] = probe
_spec.loader.exec_module(probe)

C_LIST = ROOT / "decomp/src/functions.tsv"
CENSUS = ROOT / "docs/census/functions.json"
COMPILERS = tool_paths.compilers_dir()


def default_elf() -> Path:
    elf = ROOT / "local-data/target/SLUS_213.04"
    main_repo = os.environ.get("ORQ_MAIN_REPO")
    if not elf.is_file() and main_repo:
        elf = Path(main_repo) / "local-data/target/SLUS_213.04"
    return elf


def listed_functions(path: Path = C_LIST) -> dict[str, tuple[int, int, str]]:
    """{função: (início, fim exclusivo, fonte)} de decomp/src/functions.tsv."""
    out = {}
    for raw in path.read_text(encoding="utf-8-sig").splitlines():
        cols = raw.split("#", 1)[0].split()
        if cols:
            out[cols[0]] = (int(cols[1], 0), int(cols[2], 0), cols[3])
    return out


def address_of(name: str, c_list: Path = C_LIST, census: Path = CENSUS) -> int:
    """Endereço pela lista de funções em C, depois pelo censo."""
    if c_list.is_file():
        row = listed_functions(c_list).get(name)
        if row:
            return row[0]
    if census.is_file():
        for f in json.loads(census.read_text(encoding="utf-8"))["functions"]:
            if f["name"] == name:
                return int(f["start"], 0)
    raise SystemExit(f"função desconhecida (nem em functions.tsv nem no censo): {name}")


def read_table(path: Path) -> tuple[list[str], dict[str, list[str]]]:
    """-> (cabeçalho, {função: linhas do arquivo}); comentários no meio acompanham a linha seguinte."""
    probe.load_function_flags(path)  # recusa arquivo malformado antes de reescrever
    header: list[str] = []
    entries: dict[str, list[str]] = {}
    pending: list[str] = []
    lines = path.read_text(encoding="utf-8-sig").splitlines() if path.is_file() else []
    for line in lines:
        name = line.split("#", 1)[0].split("\t")[0].strip()
        if name:
            entries[name] = pending + [line]
            pending = []
        elif entries:
            pending.append(line)
        else:
            header.append(line)
    return header + pending, entries


def write_table(path: Path, header: list[str], entries: dict[str, list[str]], c_list: Path, census: Path) -> None:
    order = sorted(entries, key=lambda n: (address_of(n, c_list, census), n))
    lines = header + [line for n in order for line in entries[n]]
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    tmp.write_text("".join(line + "\n" for line in lines), encoding="utf-8")
    os.replace(tmp, path)


def add(name: str, flags: str, path: Path = probe.FUNCTION_FLAGS, c_list: Path = C_LIST, census: Path = CENSUS) -> None:
    flags = " ".join(flags.split())
    if not flags or "#" in flags:
        raise SystemExit(f"flags inválidas: {flags!r}")
    if sorted(flags.split()) == sorted(probe.PINNED_FLAGS.split()):
        raise SystemExit(f"{flags!r} é a flag fixada; não é uma exceção")
    address_of(name, c_list, census)
    header, entries = read_table(path)
    comments = entries.get(name, [""])[:-1]
    entries[name] = comments + [f"{name}\t{flags}"]
    write_table(path, header, entries, c_list, census)


def remove(name: str, path: Path = probe.FUNCTION_FLAGS, c_list: Path = C_LIST, census: Path = CENSUS) -> None:
    header, entries = read_table(path)
    if entries.pop(name, None) is None:
        raise SystemExit(f"sem exceção para {name}")
    write_table(path, header, entries, c_list, census)


def check(elf: Path, compilers: Path = COMPILERS, jobs: int = 1, path: Path = probe.FUNCTION_FLAGS,
          c_list: Path = C_LIST, source_root: Path | None = None) -> list[str]:
    """Lista de problemas (vazia = todas as exceções são necessárias e corretas)."""
    table = probe.load_function_flags(path)
    if not table:
        return []
    listed = listed_functions(c_list)
    source_root = source_root or c_list.parent
    cand = next((c for c in probe.candidates(compilers, [probe.PINNED_COMPILER]) if c["id"] == probe.PINNED_COMPILER), None)
    if cand is None:
        raise SystemExit(f"toolchain fixado não encontrada em {compilers}")
    if not elf.is_file():
        raise SystemExit(f"ELF de referência não encontrado: {elf}")

    def one(item):
        name, flags = item
        if name not in listed:
            return f"{name}: não está em {c_list.name}"
        start, end, src = listed[name]
        ref = probe.reference_bytes(elf, start, end)
        with tempfile.TemporaryDirectory() as tmp:
            pinned = probe.try_flags(cand, source_root / src, name, ref, probe.PINNED_FLAGS, Path(tmp))[0]
            if pinned["status"] == "BATE":
                return f"{name}: casa com a flag fixada ({probe.PINNED_FLAGS}); exceção desnecessária"
            own = probe.try_flags(cand, source_root / src, name, ref, flags, Path(tmp))[0]
            if own["status"] != "BATE":
                return f"{name}: não casa com a flag da exceção ({flags}): {own.get('detail') or own.get('diffs')}"
        return None

    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        return [p for p in pool.map(one, table.items()) if p]


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="command", required=True)
    p = sub.add_parser("add")
    p.add_argument("function")
    p.add_argument("flags", help='ex.: "-O2 -G8"')
    p = sub.add_parser("remove")
    p.add_argument("function")
    p = sub.add_parser("check")
    p.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1))
    p.add_argument("--elf", type=Path, default=None)
    p.add_argument("--compilers", type=Path, default=COMPILERS)
    argv = list(sys.argv[1:] if argv is None else argv)
    # "-O2 -G8" começa com "-": sem o "--", o argparse trataria as flags como opção.
    if argv[:1] == ["add"] and len(argv) == 3:
        argv.insert(1, "--")
    a = ap.parse_args(argv)
    if a.command == "add":
        add(a.function, a.flags)
        print(f"exceção gravada: {a.function}\t{' '.join(a.flags.split())}")
    elif a.command == "remove":
        remove(a.function)
        print(f"exceção removida: {a.function}")
    else:
        problems = check(a.elf or default_elf(), a.compilers, a.jobs)
        for line in problems:
            print(line)
        total = len(probe.load_function_flags())
        print(f"{total - len(problems)} / {total} exceções necessárias e corretas")
        return 1 if problems else 0
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
