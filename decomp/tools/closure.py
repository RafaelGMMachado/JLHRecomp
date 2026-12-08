#!/usr/bin/env python3
"""Closure metric: how much of the call tree of each game subsystem is already in C.

Reads the splat assembly (decomp/asm), the census, the list of C functions and
docs/progress/roots.tsv; writes closure.tsv, blockers.tsv and CLOSURE.md under
docs/progress/. Nothing here takes part in the build.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
# Origins that the native port replaces: counted apart and never descended into.
REPLACED = frozenset({"sdk", "middleware", "libc", "cxx_runtime"})
TOP = 20

CALL = re.compile(r"\*/\s+(?:jal|j)\s+([A-Za-z_]\w*)\s*(?:/\*.*)?$")
SYMREF = re.compile(r"%(?:hi|lo|gp_rel)\(\s*\(?\s*([A-Za-z_]\w*)")
DATAWORD = re.compile(r"\.word\s+([A-Za-z_]\w*)")


def build_graph(asm_dir: Path):
    """Return (direct, indirect): function name -> set of function names.

    direct: `jal`/`j` whose target is the start of a function.
    indirect: the function takes the address of a function (%hi/%lo), or refers to
    a data block that holds function pointers, possibly through further data blocks
    (vtables, callback tables). Jump tables (`jtbl_`) are internal to a function.
    """
    calls: dict[str, set] = {}
    refs: dict[str, set] = {}
    for path in sorted(asm_dir.rglob("*.s")):
        current = None
        with path.open(encoding="utf-8", errors="replace") as handle:
            for line in handle:
                if line.startswith("glabel "):
                    current = line.split()[1]
                    calls.setdefault(current, set())
                    refs.setdefault(current, set())
                elif line.startswith("endlabel "):
                    current = None
                elif current:
                    match = CALL.search(line)
                    if match:
                        calls[current].add(match.group(1))
                    elif "%" in line:
                        refs[current].update(SYMREF.findall(line))

    data: dict[str, set] = {}  # data symbol -> symbols stored in its words
    for path in sorted(asm_dir.rglob("*.s")):
        block = None
        with path.open(encoding="utf-8", errors="replace") as handle:
            for line in handle:
                if line.startswith("dlabel "):
                    block = line.split()[1]
                    data.setdefault(block, set())
                elif line.startswith(("enddlabel ", "glabel ", ".section")):
                    block = None
                elif block and not block.startswith("jtbl_"):
                    match = DATAWORD.search(line)
                    if match:
                        data[block].add(match.group(1))

    cache: dict[str, frozenset] = {}

    def pointers(symbol: str) -> frozenset:
        """Functions reachable from a data block by following data pointers."""
        if symbol not in cache:
            found, seen, stack = set(), {symbol}, [symbol]
            while stack:
                for word in data.get(stack.pop(), ()):
                    if word in calls:
                        found.add(word)
                    elif word in data and word not in seen:
                        seen.add(word)
                        stack.append(word)
            cache[symbol] = frozenset(found)
        return cache[symbol]

    direct, indirect = {}, {}
    for name in calls:
        direct[name] = {t for t in calls[name] if t in calls}
        targets = set()
        for symbol in refs[name]:
            if symbol in calls:
                targets.add(symbol)
            elif symbol in data:
                targets |= pointers(symbol)
        indirect[name] = targets - direct[name] - {name}
    return direct, indirect


def reach(roots, funcs, edges):
    """Walk from the roots. Return (reached game/unknown set, replaced boundary set)."""
    inside, boundary = set(), set()
    stack = list(roots)
    while stack:
        name = stack.pop()
        if name in inside or name in boundary:
            continue
        if funcs[name]["origin"] in REPLACED:
            boundary.add(name)
            continue
        inside.add(name)
        for graph in edges:
            stack.extend(t for t in graph.get(name, ()) if t in funcs)
    return inside, boundary


def exclusive_bytes(roots, inside, funcs, edges):
    """Asm bytes of each function's exclusive subtree (dominator tree).

    f dominates g when every path from the roots to g goes through f. The value of
    f is the sum of the sizes of the asm functions it dominates, itself included.
    """
    top = ""  # virtual node above all root functions
    succ = {n: sorted({t for g in edges for t in g.get(n, ()) if t in inside}) for n in inside}
    succ[top] = sorted(r for r in set(roots) if r in inside)
    order, seen, stack = [], {top}, [(top, iter(succ[top]))]
    while stack:
        node, children = stack[-1]
        for child in children:
            if child not in seen:
                seen.add(child)
                stack.append((child, iter(succ[child])))
                break
        else:
            order.append(node)
            stack.pop()
    number = {n: i for i, n in enumerate(order)}  # postorder
    preds: dict[str, list] = {n: [] for n in order}
    for node in order:
        for child in succ[node]:
            preds[child].append(node)
    # Cooper, Harvey and Kennedy iterative dominator algorithm.
    idom = {top: top}
    changed = True
    while changed:
        changed = False
        for node in reversed(order[:-1]):
            new = None
            for pred in preds[node]:
                if pred not in idom:
                    continue
                if new is None:
                    new = pred
                    continue
                a, b = pred, new
                while a != b:
                    while number[a] < number[b]:
                        a = idom[a]
                    while number[b] < number[a]:
                        b = idom[b]
                new = a
            if idom.get(node) != new:
                idom[node] = new
                changed = True
    total = {n: (funcs[n]["size"] if n and not funcs[n]["c"] else 0) for n in order}
    for node in order[:-1]:  # children come before their dominator in postorder
        total[idom[node]] += total[node]
    del total[top]
    return total


def measure(names, funcs):
    c = [n for n in names if funcs[n]["c"]]
    total_bytes = sum(funcs[n]["size"] for n in names)
    c_bytes = sum(funcs[n]["size"] for n in c)
    return {"functions": len(names), "bytes": total_bytes, "c_functions": len(c), "c_bytes": c_bytes,
            "pct_functions": percent(len(c), len(names)), "pct_bytes": percent(c_bytes, total_bytes)}


def percent(part: int, whole: int) -> float:
    # Round down, so that 100.0 only appears when nothing is left.
    return (part * 1000 // whole) / 10 if whole else 100.0


def analyze_root(roots, funcs, direct, indirect):
    by_direct, _ = reach(roots, funcs, [direct])
    inside, boundary = reach(roots, funcs, [direct, indirect])
    blocked = exclusive_bytes(roots, inside, funcs, [direct, indirect])
    ranking = sorted((n for n in inside if not funcs[n]["c"]),
                     key=lambda n: (-blocked[n], funcs[n]["start"]))
    return {
        "total": measure(inside, funcs),
        "direct": measure(by_direct, funcs),
        "indirect_only": measure(inside - by_direct, funcs),
        "replaced": {"functions": len(boundary), "bytes": sum(funcs[n]["size"] for n in boundary)},
        "inside": inside,
        "blocked": blocked,
        "ranking": ranking,
    }


def load_funcs(census: Path, c_list: Path):
    in_c = set()
    for raw in c_list.read_text(encoding="utf-8-sig").splitlines():
        cols = raw.split("#", 1)[0].split()
        if len(cols) >= 4:
            in_c.add(cols[0])
    entries = json.loads(census.read_text(encoding="utf-8-sig"))["functions"]
    return {f["name"]: {"start": int(f["start"], 0), "size": f["size"], "origin": f["origin"],
                        "c": f["name"] in in_c} for f in entries}


def load_roots(path: Path, funcs):
    """name -> {functions, descriptions, evidence}; rows with the same name are joined."""
    roots: dict[str, dict] = {}
    for line_no, raw in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        if not raw.strip() or raw.startswith("#"):
            continue
        cols = raw.split("\t")
        if len(cols) != 4 or not all(c.strip() for c in cols):
            raise SystemExit(f"{path}:{line_no}: esperado nome, função, descrição e evidência separados por TAB")
        name, func, description, evidence = (c.strip() for c in cols)
        if func not in funcs:
            raise SystemExit(f"{path}:{line_no}: função fora do censo: {func}")
        if funcs[func]["origin"] in REPLACED:
            raise SystemExit(f"{path}:{line_no}: raiz substituída pelo port ({funcs[func]['origin']}): {func}")
        entry = roots.setdefault(name, {"functions": [], "descriptions": [], "evidence": []})
        entry["functions"].append(func)
        entry["descriptions"].append(description)
        entry["evidence"].append(evidence)
    if not roots:
        raise SystemExit(f"{path}: nenhuma raiz")
    return roots


def global_blockers(results, funcs):
    """Rows (function, size, unblocked bytes, roots) for every reachable asm function."""
    rows: dict[str, list] = {}
    for root, result in results.items():
        for name in result["ranking"]:
            row = rows.setdefault(name, [0, []])
            row[0] = max(row[0], result["blocked"][name])
            row[1].append(root)
    return [(n, funcs[n]["size"], rows[n][0], rows[n][1])
            for n in sorted(rows, key=lambda n: (-rows[n][0], -len(rows[n][1]), funcs[n]["start"]))]


COLUMNS = ["raiz", "funcoes_raiz", "funcoes", "bytes", "funcoes_c", "bytes_c", "pct_funcoes_c",
           "pct_bytes_c", "diretas_funcoes", "diretas_pct_bytes_c", "so_indiretas_funcoes",
           "so_indiretas_bytes", "substituidas_funcoes", "substituidas_bytes"]


def closure_tsv(roots, results) -> str:
    lines = ["\t".join(COLUMNS)]
    for name, r in results.items():
        t = r["total"]
        lines.append("\t".join(str(v) for v in (
            name, ",".join(roots[name]["functions"]), t["functions"], t["bytes"], t["c_functions"],
            t["c_bytes"], t["pct_functions"], t["pct_bytes"], r["direct"]["functions"],
            r["direct"]["pct_bytes"], r["indirect_only"]["functions"], r["indirect_only"]["bytes"],
            r["replaced"]["functions"], r["replaced"]["bytes"])))
    return "\n".join(lines) + "\n"


def blockers_tsv(blockers) -> str:
    lines = ["funcao\ttamanho\tbytes_desbloqueados\traizes"]
    lines += [f"{n}\t{size}\t{value}\t{','.join(names)}" for n, size, value, names in blockers]
    return "\n".join(lines) + "\n"


def closure_md(roots, results, funcs) -> str:
    out = [
        "# Fechamento por subsistema",
        "",
        "Gerado por `python decomp/tools/closure.py`; não edite à mão. Raízes em [`roots.tsv`](roots.tsv).",
        "Um subsistema pode começar a ser portado quando a árvore de chamadas dele chegar a 100% em C.",
        "",
        "## Definições",
        "",
        "- **Alcançáveis**: funções a partir das raízes por arestas diretas (`jal`/`j` para início de função) "
        "e indiretas (endereço de função tomado no código, ou ponteiro de função em dados referidos pela "
        "função, seguindo ponteiros entre blocos de dados). Tabelas de salto (`jtbl_`) são internas.",
        "- **Só indiretas**: não alcançadas só com arestas diretas. As indiretas são uma aproximação por "
        "excesso (a tabela inteira conta, mesmo que só uma entrada seja usada). `jalr` com ponteiro que não "
        "aparece como símbolo no código nem nos dados (montado em execução) não gera aresta.",
        f"- **Substituídas**: origem {', '.join(sorted(REPLACED))}; o port troca por outra coisa. Ficam fora "
        "dos totais e a busca não desce nelas. Origem `unknown` conta como código a decompilar.",
        "- **Bytes desbloqueados**: bytes em asm da subárvore exclusiva da função (árvore de dominadores): "
        "ela mesma mais o que só se alcança passando por ela. Converter a função não converte essa subárvore; "
        "o número mede quanto do fechamento depende dela. Em `blockers.tsv` vale o maior valor entre as raízes.",
        "- Percentuais arredondados para baixo.",
        "",
        "## Resumo",
        "",
        "| Raiz | Funções | Bytes | % C (funções) | % C (bytes) | Diretas (% C bytes) | Só indiretas "
        "(funções / bytes) | Substituídas (funções / bytes) |",
        "|---|---:|---:|---:|---:|---:|---:|---:|",
    ]
    for name, r in results.items():
        t, d, i, s = r["total"], r["direct"], r["indirect_only"], r["replaced"]
        out.append(f"| {name} | {t['functions']} | {t['bytes']} | {t['pct_functions']} | {t['pct_bytes']} | "
                   f"{d['functions']} ({d['pct_bytes']}) | {i['functions']} / {i['bytes']} | "
                   f"{s['functions']} / {s['bytes']} |")
    for name, r in results.items():
        out += ["", f"## {name}", ""]
        info = roots[name]
        for func, description, evidence in zip(info["functions"], info["descriptions"], info["evidence"]):
            out.append(f"- `{func}`: {description}. Evidência: {evidence}")
        out.append("")
        if not r["ranking"]:
            out.append("Nada em asm: o fechamento está todo em C.")
            continue
        out += [f"{min(TOP, len(r['ranking']))} funções em asm que mais bytes bloqueiam:", "",
                "| Função | Tamanho | Bytes desbloqueados |", "|---|---:|---:|"]
        out += [f"| `{n}` | {funcs[n]['size']} | {r['blocked'][n]} |" for n in r["ranking"][:TOP]]
    return "\n".join(out) + "\n"


def public(result, funcs):
    data = {k: result[k] for k in ("total", "direct", "indirect_only", "replaced")}
    data["blockers"] = [{"function": n, "size": funcs[n]["size"], "bytes_unblocked": result["blocked"][n]}
                        for n in result["ranking"][:TOP]]
    return data


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--repo", type=Path, default=ROOT, help="raiz do repositório")
    ap.add_argument("--roots", type=Path, help="padrão: docs/progress/roots.tsv")
    ap.add_argument("--out-dir", type=Path, help="padrão: docs/progress")
    ap.add_argument("--root", metavar="FUNC", help="consulta avulsa de uma função; não grava arquivos")
    ap.add_argument("--json", action="store_true", help="imprime o resultado em JSON")
    a = ap.parse_args(argv)
    progress = a.repo / "docs/progress"
    funcs = load_funcs(a.repo / "docs/census/functions.json", a.repo / "decomp/src/functions.tsv")
    direct, indirect = build_graph(a.repo / "decomp/asm")
    missing = sorted(set(funcs) - set(direct))
    if missing:
        raise SystemExit(f"{len(missing)} funções do censo sem código no asm, ex.: {missing[0]}")

    if a.root:
        if a.root not in funcs:
            raise SystemExit(f"função fora do censo: {a.root}")
        roots = {a.root: {"functions": [a.root]}}
    else:
        roots = load_roots(a.roots or progress / "roots.tsv", funcs)
    results = {name: analyze_root(info["functions"], funcs, direct, indirect) for name, info in roots.items()}

    if not a.root:
        out_dir = a.out_dir or progress
        out_dir.mkdir(parents=True, exist_ok=True)
        for filename, text in (("closure.tsv", closure_tsv(roots, results)),
                               ("blockers.tsv", blockers_tsv(global_blockers(results, funcs))),
                               ("CLOSURE.md", closure_md(roots, results, funcs))):
            (out_dir / filename).write_text(text, encoding="utf-8", newline="\n")

    if a.json:
        json.dump({n: public(r, funcs) for n, r in results.items()}, sys.stdout, indent=2)
        print()
        return 0
    for name, r in results.items():
        t = r["total"]
        print(f"{name}: {t['c_functions']}/{t['functions']} funções em C ({t['pct_functions']}%), "
              f"{t['c_bytes']}/{t['bytes']} bytes ({t['pct_bytes']}%); só indiretas "
              f"{r['indirect_only']['functions']}; substituídas {r['replaced']['functions']}")
        if a.root:
            for n in r["ranking"][:TOP]:
                print(f"  {n}\t{funcs[n]['size']}\t{r['blocked'][n]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
