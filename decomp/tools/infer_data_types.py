#!/usr/bin/env python3
"""Deduz o tipo de símbolos D_ pelo conteúdo, lendo decomp/asm/data (saída do splat).

Tudo aqui é HIPÓTESE com confiança `alta` ou `media`; só as altas entram no cabeçalho de
contexto do m2c (marcadas `deduzido`). Nada disso vale para o build.

Uso: python decomp/tools/infer_data_types.py   # lista as deduções (símbolo, tipo, confiança)
Só biblioteca padrão do Python.
"""
from __future__ import annotations

import ast
import math
import re
import struct
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DEFAULT_ASM = REPO / "decomp" / "asm"

LABEL_RE = re.compile(r"^(?:dlabel|jlabel|glabel)\s+(\S+)")
ADDR_RE = re.compile(r"_([0-9A-Fa-f]{8})$")
COMMENT_RE = re.compile(r"^\s*/\*.*?\*/")
DIRECTIVE_RE = re.compile(r"^\s*\.(word|short|half|byte|float|double|asciz|ascii|space|align)\b\s*(.*)$")
SIZES = {"word": 4, "short": 2, "half": 2, "byte": 1, "float": 4, "double": 8}


def _string(operand: str) -> str:
    try:
        return ast.literal_eval(operand.strip())
    except (SyntaxError, ValueError):
        return "\x00?"


def item_size(directive: str, operand: str) -> int:
    if directive in ("ascii", "asciz"):
        return len(_string(operand)) + (directive == "asciz")
    if directive == "space":
        return int(operand.split(",")[0], 0)
    return SIZES.get(directive, 0)


def parse_data_text(text: str) -> list[dict]:
    """Símbolos de um .s de dados: {name, addr, items: [(diretiva, operando)], end}."""
    symbols, cur = [], None
    for line in text.splitlines():
        m = LABEL_RE.match(line)
        if m:
            a = ADDR_RE.search(m.group(1))
            if a:
                cur = {"name": m.group(1), "addr": int(a.group(1), 16), "items": []}
                symbols.append(cur)
            continue
        if line.startswith(("enddlabel", "nonmatching")):
            if cur and cur["name"] in line:
                cur = None
            continue
        if cur is None:
            continue
        d = DIRECTIVE_RE.match(COMMENT_RE.sub("", line))
        if not d:
            continue
        kind, rest = d.group(1), d.group(2).strip()
        if kind in ("ascii", "asciz"):
            cur["items"].append((kind, rest))
        elif kind == "align":
            continue
        else:
            for op in rest.split(",") if kind != "space" else [rest]:
                cur["items"].append((kind, op.strip()))
    for i, s in enumerate(symbols):
        if i + 1 < len(symbols):
            s["end"] = symbols[i + 1]["addr"]
        else:
            s["end"] = s["addr"] + sum(item_size(*it) for it in s["items"])
    return symbols


def load_symbols(asm_dir: Path) -> list[dict]:
    out = []
    for path in sorted((asm_dir / "data" / "cod").glob("*.s")):
        out += parse_data_text(path.read_text(encoding="utf-8", errors="replace"))
    return sorted(out, key=lambda s: s["addr"])


def load_functions(asm_dir: Path) -> set[str]:
    names: set[str] = set()
    for path in sorted((asm_dir / "cod").glob("*.s")):
        names.update(re.findall(r"(?m)^(?:glabel|alabel)\s+(\S+)", path.read_text(encoding="utf-8", errors="replace")))
    return names


def _float_of(directive: str, op: str):
    """(valor, é_redondo) de uma palavra que pode ser float; None se não for um float plausível."""
    try:
        if directive == "float":
            v = float(op)
            bits = struct.unpack("<I", struct.pack("<f", v))[0]
        elif directive == "word" and re.fullmatch(r"0x[0-9A-Fa-f]{1,8}", op):
            bits = int(op, 16)
            v = struct.unpack("<f", struct.pack("<I", bits))[0]
        else:
            return None
    except (ValueError, OverflowError, struct.error):
        return None
    if bits == 0:
        return 0.0, True
    if math.isnan(v) or math.isinf(v) or not 1e-4 <= abs(v) <= 1e6:
        return None
    return v, bits & 0xFFF == 0


def infer(items: list[tuple[str, str]], functions: set[str]) -> dict | None:
    """{kind, confidence, decl} (decl com `{n}` no lugar do nome) ou None."""
    if not items:
        return None
    kinds = {d for d, _ in items}

    if items[0][0] in ("asciz", "ascii"):
        # uma string, seguida no máximo de bytes zero de alinhamento
        end = next((i for i, (d, _) in enumerate(items) if d == "asciz"), None)
        if end is None or any(d != "ascii" for d, _ in items[:end]):
            return None
        if any(not (d in ("byte", "short", "word") and re.fullmatch(r"(0x)?0+", o)) for d, o in items[end + 1:]):
            return None
        s = "".join(_string(o) for _, o in items[:end + 1])
        if not s or any(not (32 <= ord(c) < 127 or c in "\n\r\t") for c in s):
            return None
        return {"kind": "string", "confidence": "alta" if len(s) >= 4 else "media", "decl": "char {n}[]"}

    if kinds == {"word"}:
        ops = [o for _, o in items]
        refs = [o for o in ops if not re.fullmatch(r"(0x)?0+", o)]
        if refs and all(o in functions for o in refs):
            conf = "alta" if len(refs) >= 2 else "media"
            return {"kind": "function_table", "confidence": conf, "decl": f"void (*{{n}}[{len(ops)}])()"}
        if refs and all(re.fullmatch(r"(?:D|jtbl)_[0-9A-Fa-f]{8}", o) for o in refs):
            conf = "alta" if len(refs) >= 2 else "media"
            return {"kind": "data_pointer_table", "confidence": conf, "decl": f"void *{{n}}[{len(ops)}]"}

    if kinds <= {"word", "float"}:
        vals = [_float_of(d, o) for d, o in items]
        if any(v is None for v in vals) or not any(v[0] for v in vals):
            return None
        # `.float` já é uma leitura do splat; uma palavra crua só é alta se for um valor redondo
        high = kinds == {"float"} or all(v[1] for v in vals)
        decl = "f32 {n}" if len(vals) == 1 else f"f32 {{n}}[{len(vals)}]"
        return {"kind": "float", "confidence": "alta" if high else "media", "decl": decl}

    if kinds <= {"short", "half"}:
        conf = "alta" if len(items) >= 4 else "media"
        return {"kind": "s16_table", "confidence": conf, "decl": f"s16 {{n}}[{len(items)}]"}
    return None


def main() -> int:
    functions = load_functions(DEFAULT_ASM)
    for s in load_symbols(DEFAULT_ASM):
        r = infer(s["items"], functions) if s["name"].startswith("D_") else None
        if r:
            print(f"{s['name']}\t{r['kind']}\t{r['confidence']}\t{r['decl'].format(n=s['name'])}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
