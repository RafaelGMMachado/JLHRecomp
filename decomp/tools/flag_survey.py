#!/usr/bin/env python3
"""Mapa das flags: compila o C casado com a flag fixada e com o plano B e classifica cada função.

Classes: ambas, so_Os (só a fixada), so_O2 (só o plano B), nenhuma. Sem --range grava
docs/matching/flag_survey.tsv e docs/matching/FLAG_SURVEY.md; com --range só imprime o resumo.
"""
from __future__ import annotations

import argparse
import importlib.util
import json
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def _load(name: str):
    if name in sys.modules:
        return sys.modules[name]
    spec = importlib.util.spec_from_file_location(name, ROOT / f"decomp/tools/{name}.py")
    module = importlib.util.module_from_spec(spec)
    assert spec and spec.loader
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


rc = _load("relocatable_c")
probe = rc.probe
ff = _load("function_flags")

CLASSES = ("ambas", "so_Os", "so_O2", "nenhuma")


def classify(pinned_ok: bool, fallback_ok: bool) -> str:
    if pinned_ok:
        return "ambas" if fallback_ok else "so_Os"
    return "so_O2" if fallback_ok else "nenhuma"


def survey(functions: list[tuple], matcher, jobs: int = 1) -> list[dict]:
    """functions: (nome, início, fim, fonte); matcher(função, flags) -> (casa, detalhe). Ordena por endereço."""
    flags = (probe.PINNED_FLAGS, probe.FALLBACK_FLAGS[0])

    def one(fn):
        (os_ok, os_why), (o2_ok, o2_why) = (matcher(fn, f) for f in flags)
        return {"name": fn[0], "start": fn[1], "end": fn[2], "class": classify(os_ok, o2_ok),
                "detail": "; ".join(f"{f}: {w}" for f, w in zip(flags, (os_why, o2_why)) if w)}

    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        return list(pool.map(one, sorted(functions, key=lambda f: f[1])))


def candidate_ranges(results: list[dict], asm_starts: list[int]) -> list[dict]:
    """Trechos contíguos (ordem de endereço, entre funções em C) só com so_O2/ambas e ao menos um so_O2.

    As fronteiras são as so_Os mais próximas de cada lado; `asm` conta funções em asm entre a primeira
    e a última função do trecho, `asm_between` entre as duas fronteiras (extensão máxima possível)."""
    out = []
    run: list[int] = []
    for i, r in enumerate(results + [{"class": "fim"}]):
        if r["class"] in ("so_O2", "ambas"):
            run.append(i)
            continue
        o2 = [j for j in run if results[j]["class"] == "so_O2"]
        if o2:
            first, last = results[run[0]], results[run[-1]]
            before = next((x for x in reversed(results[:run[0]]) if x["class"] == "so_Os"), None)
            after = next((x for x in results[run[-1] + 1:] if x["class"] == "so_Os"), None)
            low = before["end"] if before else 0
            high = after["start"] if after else 1 << 32
            out.append({"first": first, "last": last, "functions": len(run), "so_O2": len(o2),
                        "before": before, "after": after,
                        "asm": sum(first["start"] <= a < last["end"] for a in asm_starts),
                        "asm_between": sum(low <= a < high for a in asm_starts)})
        run = []
    return out


def render_tsv(results: list[dict]) -> str:
    return "# função\tinício\tfim\tclasse\n" + "".join(
        f"{r['name']}\t0x{r['start']:08x}\t0x{r['end']:08x}\t{r['class']}\n" for r in results)


def _fn(r) -> str:
    return f"`{r['name']}` (0x{r['start']:08x})" if r else "—"


def render_md(results: list[dict], asm_starts: list[int]) -> str:
    fallback = probe.FALLBACK_FLAGS[0]
    lines = ["# Mapa das flags", "",
             "Gerado por `python decomp/tools/flag_survey.py`; não editar à mão. Cada função em C de "
             f"`decomp/src/functions.tsv` é compilada com `{probe.PINNED_FLAGS}` e com `{fallback}` e comparada com o "
             "ELF de referência (campos com relocação comparam só o opcode). Lista completa em "
             "[`flag_survey.tsv`](flag_survey.tsv).", "",
             "## Totais", "", "| Classe | Funções |", "|---|---:|"]
    lines += [f"| `{c}` | {sum(r['class'] == c for r in results)} |" for c in CLASSES]
    lines += [f"| total | {len(results)} |", "", f"## Faixas candidatas a arquivo `{fallback}`", "",
              "Trechos contíguos, em ordem de endereço, só com `so_O2`/`ambas` e ao menos uma `so_O2`. "
              "`asm` conta funções em asm (censo) dentro do trecho; `asm entre fronteiras`, entre as duas `so_Os` "
              "vizinhas. Faixa é hipótese: a flag das funções em asm não foi medida.", ""]
    ranges = candidate_ranges(results, asm_starts)
    if ranges and not any(r["class"] == "so_Os" for r in results):
        lines += ["**Sem fronteiras:** nenhuma função em C é `so_Os`, então o trecho abaixo cobre tudo o que foi medido "
                  "e não delimita nenhum arquivo. O mapa não sustenta exceção por faixa.", ""]
    if ranges:
        lines += ["| Primeira | Última | Funções em C | `so_O2` | asm | `so_Os` antes | `so_Os` depois | asm entre fronteiras |",
                  "|---|---|---:|---:|---:|---|---|---:|"]
        lines += [f"| {_fn(g['first'])} | {_fn(g['last'])} | {g['functions']} | {g['so_O2']} | {g['asm']} | "
                  f"{_fn(g['before'])} | {_fn(g['after'])} | {g['asm_between']} |" for g in ranges]
    else:
        lines.append("Nenhuma.")
    only = [r for r in results if r["class"] == "so_O2"]
    if only:
        low, high = only[0]["start"], only[-1]["end"]
        inside = [r for r in results if low <= r["start"] < high]
        lines += ["", "## Funções `so_O2`", ""] + [f"- {_fn(r)}" for r in only]
        lines += ["", f"Entre a primeira e a última (0x{low:08x}–0x{high:08x}): {len(inside)} funções em C "
                  f"({sum(r['class'] == 'ambas' for r in inside)} `ambas`, {sum(r['class'] == 'so_Os' for r in inside)} "
                  f"`so_Os`, {len(only)} `so_O2`) e {sum(low <= a < high for a in asm_starts)} funções em asm."]
    none = [r for r in results if r["class"] == "nenhuma"]
    if none:
        lines += ["", "## `nenhuma` (a investigar: a função casa no build)", ""]
        lines += [f"- {_fn(r)}: {r['detail']}" for r in none]
    return "\n".join(lines) + "\n"


def make_matcher(compiler: dict, elf: Path, source_root: Path, work: Path, cache_dir):
    """Mesmo caminho do build (relocatable_c.build_one, com o cache de objetos)."""
    image = elf.read_bytes()
    tool_key = rc.tool_fingerprint(compiler) if cache_dir else ""
    dirs = {}
    for i, flags in enumerate((probe.PINNED_FLAGS, probe.FALLBACK_FLAGS[0])):
        dirs[flags] = work / f"flags{i}"
        dirs[flags].mkdir(parents=True, exist_ok=True)

    def matcher(fn, flags):
        name, start, end, src = fn
        source = source_root / src
        if not source.is_file():
            return False, f"fonte não encontrada: {src}"
        err, _hit = rc.build_one(compiler, (name, start, end, source, None), flags, tool_key, dirs[flags], cache_dir)
        if err:
            return False, " ".join(err.split())[:300]
        body, relocs, _real, _syms = probe.object_function(dirs[flags] / f"{name}.o", name)
        cmp = probe.compare(probe.slice_elf(image, start, end), body, relocs)
        return cmp["match"], "" if cmp["match"] else f"{cmp['diffs']} palavra(s) diferente(s)"

    return matcher


def default_cache() -> Path:
    """Mesma ordem de build_relocatable.ps1."""
    if os.environ.get("JLH_C_CACHE"):
        return Path(os.environ["JLH_C_CACHE"])
    return Path(os.environ.get("ORQ_MAIN_REPO") or ROOT) / "local-data/cache/c-objects"


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--range", help="INÍCIO-FIM (endereços, fim exclusivo); só imprime, não grava")
    ap.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1))
    ap.add_argument("--elf", type=Path, default=None)
    ap.add_argument("--compilers", type=Path, default=ff.COMPILERS)
    ap.add_argument("--c-list", type=Path, default=ff.C_LIST)
    ap.add_argument("--census", type=Path, default=ff.CENSUS)
    ap.add_argument("--work", type=Path, default=ROOT / "local-data/build/flag-survey")
    ap.add_argument("--cache-dir", type=Path, default=None)
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--out-dir", type=Path, default=ROOT / "docs/matching")
    a = ap.parse_args(argv)

    functions = [(n, s, e, src) for n, (s, e, src) in ff.listed_functions(a.c_list).items()]
    if a.range:
        low, sep, high = a.range.partition("-")
        if not sep:
            raise SystemExit("--range: esperado INÍCIO-FIM")
        functions = [f for f in functions if int(low, 0) <= f[1] < int(high, 0)]
    elf = a.elf or ff.default_elf()
    if not elf.is_file():
        raise SystemExit(f"ELF de referência não encontrado: {elf}")
    compiler = next((c for c in probe.candidates(a.compilers, [probe.PINNED_COMPILER])
                     if c["id"] == probe.PINNED_COMPILER), None)
    if compiler is None:
        raise SystemExit(f"toolchain fixado não encontrada em {a.compilers}")
    cache = None if a.no_cache else (a.cache_dir or default_cache())
    results = survey(functions, make_matcher(compiler, elf, a.c_list.parent, a.work, cache), a.jobs)
    census = json.loads(a.census.read_text(encoding="utf-8"))["functions"]
    asm_starts = [int(f["start"], 0) for f in census if f["status"] == "asm"]
    report = render_md(results, asm_starts)
    if a.range:
        print(report)
    else:
        a.out_dir.mkdir(parents=True, exist_ok=True)
        (a.out_dir / "flag_survey.tsv").write_text(render_tsv(results), encoding="utf-8")
        (a.out_dir / "FLAG_SURVEY.md").write_text(report, encoding="utf-8")
        print(", ".join(f"{c}={sum(r['class'] == c for r in results)}" for c in CLASSES))
    return 1 if any(r["class"] == "nenhuma" for r in results) else 0


if __name__ == "__main__":
    raise SystemExit(main())
