#!/usr/bin/env python3
"""Portão de portabilidade do decomp/src (catraca). Regras em docs/PORTABILITY.md.

Cada .c passa pelo front end do clang que vem no zig (`zig clang -cc1 -fsyntax-only`, vários
arquivos por processo) para x86-64 e i386 Windows, com os avisos de
portabilidade como erro, e por um lint textual (`long`; literal inteiro convertido em ponteiro).
As violações são comparadas com decomp/config/portability_baseline.tsv: falha só o que passar da
contagem registrada (arquivo novo = base zero). Nada é compilado para o jogo.

Código de saída: 0 aprovado, 1 reprovado, 2 falha da ferramenta (ex.: zig ausente).
"""
from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "decomp/src"
STRUCTS = ROOT / "decomp/include/structs"
BASELINE = ROOT / "decomp/config/portability_baseline.tsv"
HOST_HEADER = ROOT / "decomp/include/host_check.h"
ARCHES = {"x86_64": "x86_64-pc-windows-gnu", "i386": "i386-pc-windows-gnu"}
BATCH = 150  # arquivos por processo (limite de linha de comando do Windows: 32767)
WARNINGS = ("int-to-pointer-cast", "pointer-to-int-cast", "int-conversion", "implicit-function-declaration",
            "implicit-int", "incompatible-pointer-types", "incompatible-function-pointer-types")

_DIAG = re.compile(r"^(?P<path>\S.*?):\d+:\d+: (?:fatal )?error: (?P<msg>.*?)"
                   r"(?: \[(?:-Werror,)?-W(?P<flag>[\w-]+)(?:,[^\]]*)?\])?\s*$")
_INCLUDED = re.compile(r"^In file included from (?P<path>.+?):\d+:")
_NOISE = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.S)
_LONG = re.compile(r"\blong\s+long\b|\b(long)\b")
_WORD = r"[A-Za-z_]\w*"
_STARS = r"(?:\*\s*(?:(?:const|volatile)\b\s*)?)+"
_CAST = (rf"\(\s*{_WORD}(?:\s+{_WORD})*\s*(?:{_STARS}"                  # (T *)
         rf"|\(\s*{_STARS}\)\s*\((?:[^()]|\([^()]*\))*\)\s*)\)")        # (T (*)(...))
# Literal diferente de zero (0 é o ponteiro nulo, portável).
_LITERAL_PTR = re.compile(_CAST + r"[\s(]*-?\s*(?:0[xX]0*[1-9A-Fa-f][0-9A-Fa-f]*|[1-9]\d*|0[0-7]*[1-7][0-7]*)[uUlL]*\b(?!\.)")


class ToolError(Exception):
    pass


def lint(text: str) -> Counter:
    """Violações textuais, ignorando comentários e literais de string/caractere."""
    code = _NOISE.sub(lambda m: " " * len(m.group(0)) if m.group(0)[0] == "/" else '""', text)
    found = Counter()
    found["lint:long"] = sum(1 for m in _LONG.finditer(code) if m.group(1))
    found["lint:literal-pointer"] = len(_LITERAL_PTR.findall(code))
    return +found


def parse_diagnostics(output: str, names: set[str]) -> dict[str, Counter]:
    """{arquivo: {regra: contagem}}. Erro dentro de um header conta para o .c que o incluiu."""
    found: dict[str, Counter] = {}
    root, in_stack = None, False
    for line in output.splitlines():
        inc = _INCLUDED.match(line)
        if inc:
            if not in_stack:
                root, in_stack = inc.group("path").replace("\\", "/"), True
            continue
        in_stack = False
        m = _DIAG.match(line)
        if not m:
            if line.startswith(("error:", "fatal error:")):
                raise ToolError(f"zig clang: {line}")
            continue
        path = m.group("path").replace("\\", "/")
        name = path if path in names else root
        if name not in names:
            raise ToolError(f"diagnóstico sem arquivo de origem: {line}")
        rule = m.group("flag")
        if rule:
            rule = rule.replace("-to-void-", "-to-")
        elif "negative size" in m.group("msg"):
            rule = "static-assert"
        else:
            rule = "compile-error"
        found.setdefault(name, Counter())[rule] += 1
    return found


def compile_check(zig: str, src: Path, names: list[str], arch: str) -> dict[str, Counter]:
    """Checa os arquivos `names` (relativos a `src`) -> {arquivo: {"arch:regra": contagem}}."""
    cmd = [zig, "clang", "-cc1", "-triple", ARCHES[arch], "-fsyntax-only", "-std=gnu89", "-ffreestanding",
           "-ferror-limit", "0", "-Wno-everything", *[f"-Werror={w}" for w in WARNINGS],
           "-include", HOST_HEADER.as_posix(), *names]
    try:
        p = subprocess.run(cmd, cwd=src, capture_output=True, text=True, encoding="utf-8", errors="replace",
                           timeout=600)
    except (OSError, subprocess.TimeoutExpired) as exc:
        raise ToolError(f"{names[0]}... ({arch}): {exc}") from exc
    # Depois de um erro fatal o clang pode calar os arquivos seguintes: refaz o lote um a um.
    if len(names) > 1 and "fatal error:" in p.stderr:
        merged: dict[str, Counter] = {}
        for name in names:
            merged.update(compile_check(zig, src, [name], arch))
        return merged
    found = parse_diagnostics(p.stderr, set(names))
    if p.returncode != 0 and not found:  # nunca tratar falha do zig como "arquivo limpo"
        raise ToolError(f"{names[0]}... ({arch}): zig clang saiu com {p.returncode}: {p.stderr.strip()[-800:]}")
    return {name: Counter({f"{arch}:{rule}": n for rule, n in rules.items()}) for name, rules in found.items()}


def scan(src: Path, structs: Path, zig: str, jobs: int) -> dict[tuple[str, str], int]:
    """{(arquivo, regra): contagem}. Headers de structs/ passam só pelo lint (o compilador os vê via .c)."""
    names = sorted(p.relative_to(src).as_posix() for p in src.rglob("*.c"))
    if not names:
        raise ToolError(f"nenhum .c em {src}")
    results = {n: lint((src / n).read_text(encoding="utf-8-sig", errors="replace")) for n in names}
    batches = [(names[i:i + BATCH], arch) for arch in ARCHES for i in range(0, len(names), BATCH)]
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        for found in pool.map(lambda b: compile_check(zig, src, b[0], b[1]), batches):
            for name, rules in found.items():
                results[name].update(rules)
    if structs.is_dir():
        for h in sorted(structs.rglob("*.h")):
            results["include/structs/" + h.relative_to(structs).as_posix()] = lint(
                h.read_text(encoding="utf-8-sig", errors="replace"))
    return {(name, rule): n for name, found in results.items() for rule, n in found.items() if n}


def load_baseline(path: Path) -> dict[tuple[str, str], int]:
    if not path.is_file():
        return {}
    out: dict[tuple[str, str], int] = {}
    for line_no, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        if not raw.strip() or raw.startswith("#"):
            continue
        cols = raw.split("\t")
        if len(cols) != 3 or not cols[2].strip().isdigit() or (cols[0], cols[1]) in out:
            raise ToolError(f"{path}:{line_no}: esperado arquivo<TAB>regra<TAB>contagem, sem repetição")
        out[(cols[0], cols[1])] = int(cols[2])
    return out


def write_baseline(path: Path, violations: dict) -> None:
    lines = ["# Violações de portabilidade conhecidas (catraca): arquivo, regra, contagem. Só pode diminuir.",
             "# Gerado por: python decomp/tools/check_portability.py --update-baseline"]
    lines += [f"{name}\t{rule}\t{n}" for (name, rule), n in sorted(violations.items())]
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def compare(current: dict, baseline: dict):
    """-> (pioras, melhoras), listas de (arquivo, regra, base, atual)."""
    worse = [(*k, baseline.get(k, 0), n) for k, n in sorted(current.items()) if n > baseline.get(k, 0)]
    better = [(*k, n, current.get(k, 0)) for k, n in sorted(baseline.items()) if current.get(k, 0) < n]
    return worse, better


def summary(violations: dict) -> str:
    lines = []
    for group in (*ARCHES, "lint"):
        rows = {k: n for k, n in violations.items() if k[1].startswith(group + ":")}
        by_rule = Counter()
        for (_name, rule), n in rows.items():
            by_rule[rule.split(":", 1)[1]] += n
        detail = ", ".join(f"{r}={n}" for r, n in by_rule.most_common())
        lines.append(f"{group}: {sum(rows.values())} violação(ões) em {len({k[0] for k in rows})} arquivo(s)"
                     + (f" ({detail})" if detail else ""))
    return "\n".join(lines)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--src", type=Path, default=SRC)
    ap.add_argument("--structs", type=Path, default=STRUCTS)
    ap.add_argument("--baseline", type=Path, default=BASELINE)
    ap.add_argument("--zig", default=shutil.which("zig"))
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 1)
    ap.add_argument("--update-baseline", action="store_true", help="regrava a base com as violações atuais")
    a = ap.parse_args(argv)
    try:
        if not a.zig:
            raise ToolError("zig não encontrado no PATH (use --zig)")
        current = scan(a.src, a.structs, a.zig, a.jobs)
        print(summary(current))
        if a.update_baseline:
            write_baseline(a.baseline, current)
            print(f"base gravada: {a.baseline} ({len(current)} linha(s))")
            return 0
        worse, better = compare(current, load_baseline(a.baseline))
    except ToolError as exc:
        print(f"ERRO: {exc}", file=sys.stderr)
        return 2
    for name, rule, old, new in better:
        print(f"AVISO: {name} melhorou em {rule} ({old} -> {new}); remova ou atualize a linha na base")
    for name, rule, old, new in worse:
        print(f"FALHA: {name}: {rule} {old} -> {new}")
    if worse:
        print(f"portão de portabilidade REPROVADO: {len(worse)} piora(s); ver docs/PORTABILITY.md")
        return 1
    print("portão de portabilidade aprovado")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
