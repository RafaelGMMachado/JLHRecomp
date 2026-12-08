#!/usr/bin/env python3
"""Ajustes determinísticos sobre a saída do splat, guiados só por listas de endereços.

splat 0.50.1 erra a fronteira de algumas funções em torno de código morto. Duas listas
versionadas corrigem isso (endereços; nenhum byte do jogo):

* decomp/config/function_starts.txt — inícios de função que o splat funde com o código morto
  anterior. Entram numa cópia temporária do symbol_addrs.txt (`func_X = 0xX; // type:func`).
  Nos dados, o splat passa então a escrever `.word func_X`; o projeto mantém esses campos como
  número (`.word 0xXXXXXXXX`), que é o que `keep_data_literals` restaura.
* decomp/config/text_word_ranges.txt — faixas [início, fim) do .text escritas como `.word` com a
  instrução no comentário (código morto de docs/census/dead_code.tsv e o preenchimento vizinho).
  Um rótulo de função do splat que comece dentro de uma faixa é removido. Instruções com
  operando simbólico (`%gp_rel`, `%hi`, ...) ficam como instruções.

Código morto novo em dead_code.tsv precisa também de uma faixa em text_word_ranges.txt.
"""
from __future__ import annotations

import re
from bisect import bisect_right
from pathlib import Path

NONMATCHING = re.compile(r"^nonmatching\s+(\w+)\s*,")
INSTRUCTION = re.compile(r"^\s*/\*\s*([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8})\s*\*/\s*(.*?)\s*$")


def load_addresses(path: Path) -> list[int]:
    """Primeira coluna (hexadecimal, com 0x) de cada linha não comentada."""
    result = []
    for line in path.read_text(encoding="utf-8-sig").splitlines():
        fields = line.split("#", 1)[0].split()
        if fields and fields[0].lower().startswith("0x"):
            result.append(int(fields[0], 16))
    return result


def load_ranges(path: Path) -> list[tuple[int, int]]:
    """Linhas `0xINICIO 0xFIM` (fim exclusivo), em ordem e sem sobreposição."""
    result: list[tuple[int, int]] = []
    for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        fields = line.split("#", 1)[0].split()
        if not fields:
            continue
        start, end = (int(value, 16) for value in fields[:2])
        if end <= start or (result and start < result[-1][1]):
            raise ValueError(f"{path.name}:{number}: faixa fora de ordem ou vazia")
        result.append((start, end))
    return result


def symbol_hints(starts: list[int]) -> str:
    return "".join(f"func_{address:08X} = 0x{address:08X}; // type:func\n" for address in starts)


def keep_data_literals(text: str, starts: list[int]) -> str:
    wanted = {f"{address:08X}" for address in starts}

    def replace(match: re.Match[str]) -> str:
        return f".word 0x{match[1]}" if match[1] in wanted else match[0]

    return re.sub(r"\.word func_([0-9A-F]{8})\b", replace, text)


def _inside(ranges: list[tuple[int, int]], starts: list[int], address: int) -> bool:
    index = bisect_right(starts, address) - 1
    return index >= 0 and address < ranges[index][1]


def text_words(text: str, ranges: list[tuple[int, int]]) -> str:
    lows = [start for start, _ in ranges]
    lines = text.split("\n")
    out: list[str] = []
    dropped: set[str] = set()
    used: set[int] = set()
    for index, line in enumerate(lines):
        match = NONMATCHING.match(line)
        if match:
            first = next((int(found[2], 16) for found in map(INSTRUCTION.match, lines[index + 1:index + 8]) if found), None)
            if first is not None and _inside(ranges, lows, first):
                dropped.add(match[1])
                continue
        words = line.split()
        if len(words) == 2 and words[0] in ("glabel", "endlabel") and words[1] in dropped:
            continue
        instruction = INSTRUCTION.match(line)
        if instruction:
            offset, address, raw, body = instruction.groups()
            if _inside(ranges, lows, int(address, 16)):
                used.add(bisect_right(lows, int(address, 16)) - 1)
                if "%" not in body:
                    value = int.from_bytes(bytes.fromhex(raw), "little")
                    line = f"    .word 0x{value:08X}  # {offset} {address} {raw} {' '.join(body.split())}"
        out.append(line)
    unused = [ranges[i] for i in range(len(ranges)) if i not in used]
    if unused:
        raise ValueError("faixas sem instrução na saída do splat: "
                         + ", ".join(f"0x{a:08X}" for a, _ in unused[:8]))
    return "\n".join(out)
