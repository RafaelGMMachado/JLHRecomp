#!/usr/bin/env python3
"""Tabelas de saltos (`jtbl_`) de funções em C no build relocável.

A tabela do jogo continua na rodata do splat, no mesmo endereço. No build:
  - o assembly do C perde a tabela local e passa a referir `jtbl_XXXXXXXX` nos %hi/%lo;
  - as entradas `.word .L<endereço>` da rodata viram `.word <função> + deslocamento`.
Só vale se a tabela do compilador tiver exatamente os deslocamentos da tabela do jogo; qualquer
outra situação é ValueError (nunca um binário diferente em silêncio). Os arquivos versionados não
são editados.
"""
from __future__ import annotations

import argparse
import json
import re
import struct
from bisect import bisect_right
from dataclasses import dataclass
from pathlib import Path

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6
SHT_SYMTAB, SHT_REL = 2, 9

_JTBL = re.compile(r"\bjtbl_[0-9A-Fa-f]{8}\b")
_BLOCK = re.compile(r"(?ms)^dlabel (jtbl_[0-9A-Fa-f]{8})[ \t]*$(.*?)^enddlabel \1[ \t]*$")
_WORD = re.compile(r"\.word\s+(\S+)\s*$")
_LABEL_TARGET = re.compile(r"\.L([0-9A-Fa-f]{8})")
_INSN = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/\s*(.*)$")
_HILO = re.compile(r"%(?:hi|lo)\((jtbl_[0-9A-Fa-f]{8})\)")
_FUNC_HEAD = re.compile(r"(?m)^nonmatching\s+([^\s,]+)\s*,")


# ------------------------------------------------------------------ lado do jogo
def table_targets(rodata_text: str) -> dict[str, list[int] | None]:
    """{jtbl: endereços de destino} da rodata do splat; None se o bloco não for uma tabela limpa
    (entradas `.word .L...` seguidas só de preenchimento zero)."""
    out: dict[str, list[int] | None] = {}
    for block in _BLOCK.finditer(rodata_text):
        targets: list[int] | None = []
        padding = False
        for line in block.group(2).splitlines():
            if not line.strip():
                continue
            word = _WORD.search(line)
            label = _LABEL_TARGET.fullmatch(word.group(1)) if word else None
            if label and not padding:
                targets.append(int(label.group(1), 16))
            elif word and word.group(1) == "0x00000000":
                padding = True
            else:
                targets = None
                break
        out[block.group(1)] = targets or None
    return out


def table_users(asm_text: str) -> dict[str, set[str]]:
    """{jtbl: funções cujo assembly a referencia}, numa só passada pelo texto."""
    heads = [(m.start(), m.group(1)) for m in _FUNC_HEAD.finditer(asm_text)]
    out: dict[str, set[str]] = {}
    index = -1
    for ref in _JTBL.finditer(asm_text):
        while index + 1 < len(heads) and heads[index + 1][0] <= ref.start():
            index += 1
        out.setdefault(ref.group(0), set()).add(heads[index][1] if index >= 0 else "?")
    return out


@dataclass(frozen=True)
class Spec:
    """O que o jogo faz numa função com tabela(s) de saltos."""
    name: str
    refs: tuple[tuple[int, str], ...]                 # (deslocamento da instrução, jtbl)
    tables: tuple[tuple[str, tuple[int, ...]], ...]   # (jtbl, deslocamentos das entradas na função)

    def key(self) -> str:
        return repr((self.name, self.refs, self.tables))


def function_spec(name: str, start: int, end: int, body: str,
                  targets: dict[str, list[int] | None], users: dict[str, set[str]]) -> Spec | None:
    """Spec de uma função a partir do bloco `nonmatching` dela; None se ela não usa tabela."""
    if "jtbl_" not in body:
        return None
    refs: dict[int, str] = {}
    for line in body.splitlines():
        if "jtbl_" not in line:
            continue
        insn = _INSN.search(line)
        symbol = _HILO.search(insn.group(2)) if insn else None
        if not symbol:
            raise ValueError(f"{name}: referência a jtbl_ fora de %hi/%lo não suportada: {line.strip()}")
        refs[int(insn.group(1), 16) - start] = symbol.group(1)
    tables = []
    for table in sorted(set(refs.values())):
        others = users.get(table, set()) - {name}
        if others:
            raise ValueError(f"{name}: {table} é compartilhada com {', '.join(sorted(others))}; não suportado")
        entries = targets.get(table)
        if entries is None:
            raise ValueError(f"{name}: {table} ausente ou com formato inesperado na rodata")
        outside = [t for t in entries if not start <= t < end or t % 4]
        if outside:
            raise ValueError(f"{name}: {table} aponta para fora da função (0x{outside[0]:08x})")
        tables.append((table, tuple(t - start for t in entries)))
    return Spec(name, tuple(sorted(refs.items())), tuple(tables))


def rewrite_rodata(rodata_text: str, specs: list[Spec], replaced: list[tuple[str, int, int]]) -> str:
    """Troca as entradas das tabelas das `specs` por `função + deslocamento`. `replaced` são todas as
    funções cujo corpo asm saiu (nome, início, fim): nenhum rótulo .L delas pode sobrar na rodata."""
    owners = {table: (spec.name, offsets) for spec in specs for table, offsets in spec.tables}
    ranges = sorted((start, end, name) for name, start, end in replaced)
    out = rodata_text
    if owners:
        def swap(block):
            owner = owners.get(block.group(1))
            if owner is None:
                return block.group(0)
            name, offsets = owner
            pending = iter(offsets)
            body = re.sub(r"(\.word[ \t]+)\.L[0-9A-Fa-f]{8}",
                          lambda m: f"{m.group(1)}{name} + 0x{next(pending):X}", block.group(2))
            if next(pending, None) is not None:
                raise ValueError(f"{name}: {block.group(1)} tem menos entradas que o esperado")
            return block.group(0)[:block.start(2) - block.start(0)] + body + f"enddlabel {block.group(1)}"

        out = _BLOCK.sub(swap, out)
    starts = [r[0] for r in ranges]
    for ref in re.finditer(r"\.word[ \t]+\.L([0-9A-Fa-f]{8})", out):
        address = int(ref.group(1), 16)
        index = bisect_right(starts, address) - 1
        if index >= 0 and address < ranges[index][1]:
            raise ValueError(f"{ranges[index][2]}: a rodata ainda aponta para .L{address:08X}, "
                             "dentro do corpo substituído por C")
    return out


def manifest(specs: list[Spec], replaced: list[tuple[str, int, int]]) -> str:
    """O que o passo da rodata precisa saber sobre o passo de C."""
    return json.dumps({"specs": [{"name": s.name, "refs": s.refs, "tables": s.tables} for s in specs],
                       "replaced": replaced}, indent=1) + "\n"


def load_manifest(text: str) -> tuple[list[Spec], list[tuple[str, int, int]]]:
    data = json.loads(text)
    specs = [Spec(s["name"], tuple((off, table) for off, table in s["refs"]),
                  tuple((table, tuple(offsets)) for table, offsets in s["tables"])) for s in data["specs"]]
    return specs, [(name, start, end) for name, start, end in data["replaced"]]


# ------------------------------------------------------------------ objeto do compilador
class Object:
    """O mínimo de um ELF32 REL para ler .text, as relocações e a tabela local."""

    def __init__(self, data: bytes, function: str):
        self.data = data
        shoff, = struct.unpack_from("<I", data, 32)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
        raw = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
        self.sections = [{"name": self._string(raw[shstrndx][4], r[0]), "type": r[1], "offset": r[4],
                          "size": r[5], "link": r[6], "info": r[7]} for r in raw]
        symtab = next(s for s in self.sections if s["type"] == SHT_SYMTAB)
        strings = self.sections[symtab["link"]]["offset"]
        self.symbols = []
        for i in range(symtab["size"] // 16):
            st_name, value, size, _info, _other, shndx = struct.unpack_from("<IIIBBH", data, symtab["offset"] + i * 16)
            self.symbols.append({"name": self._string(strings, st_name), "value": value, "size": size, "shndx": shndx})
        fn = next((s for s in self.symbols if s["name"] == function and s["shndx"]), None)
        if fn is None:
            raise ValueError(f"{function}: símbolo ausente no objeto")
        self.name, self.section, self.value = function, fn["shndx"], fn["value"]
        self.size = fn["size"] or self.sections[fn["shndx"]]["size"] - fn["value"]

    def _string(self, base: int, offset: int) -> str:
        end = self.data.index(b"\0", base + offset)
        return self.data[base + offset:end].decode(errors="replace")

    def relocations(self, section: int):
        """(deslocamento na seção, símbolo, tipo, palavra no objeto)."""
        base = self.sections[section]["offset"]
        for rel in self.sections:
            if rel["type"] == SHT_REL and rel["info"] == section:
                for i in range(rel["size"] // 8):
                    off, info = struct.unpack_from("<II", self.data, rel["offset"] + i * 8)
                    word, = struct.unpack_from("<I", self.data, base + off)
                    yield off, self.symbols[info >> 8], info & 0xFF, word

    def text_relocations(self):
        """As relocações da função, com o deslocamento relativo ao início dela."""
        for off, symbol, kind, word in self.relocations(self.section):
            if self.value <= off < self.value + self.size:
                yield off - self.value, symbol, kind, word

    def words(self) -> list[int]:
        base = self.sections[self.section]["offset"] + self.value
        return [struct.unpack_from("<I", self.data, base + i)[0] for i in range(0, self.size, 4)]

    def is_rodata(self, shndx: int) -> bool:
        return 0 < shndx < len(self.sections) and self.sections[shndx]["name"] in (".rodata", ".rdata")

    def local_references(self) -> dict[int, tuple[int, int, int]]:
        """{deslocamento da instrução: (tipo, seção rodata, campo de 16 bits)} das relocações
        para a rodata do próprio objeto."""
        return {off: (kind, symbol["shndx"], word & 0xFFFF) for off, symbol, kind, word in self.text_relocations()
                if self.is_rodata(symbol["shndx"])}

    def local_table(self, shndx: int, offset: int, count: int) -> list[int | None]:
        """Entradas (deslocamentos na função) da tabela local em `offset`; None onde não há
        relocação para o código da própria função."""
        relocs = {off: (symbol, kind, word) for off, symbol, kind, word in self.relocations(shndx)}
        out: list[int | None] = []
        for i in range(count):
            entry = relocs.get(offset + 4 * i)
            if entry is None or entry[1] != R_MIPS_32 or entry[0]["shndx"] != self.section:
                out.append(None)
                continue
            value = entry[0]["value"] + entry[2] - self.value
            out.append(value if 0 <= value < self.size else None)
        return out


def _reference_pairs(obj: Object, spec: Spec) -> dict[str, tuple[int, int]]:
    """{jtbl do jogo: (seção, deslocamento) da tabela local que o objeto usa no lugar dela}."""
    local = obj.local_references()
    game = dict(spec.refs)
    if set(local) != set(game):
        raise ValueError(f"{spec.name}: o C não referencia tabela de saltos nas mesmas instruções que o jogo "
                         f"(jogo: {[hex(o) for o in sorted(game)]}; C: {[hex(o) for o in sorted(local)]})")
    found: dict[str, tuple[int, int]] = {}
    for off, (kind, shndx, field) in sorted(local.items()):
        if kind != R_MIPS_LO16:
            continue
        table = game[off]
        if found.setdefault(table, (shndx, field)) != (shndx, field):
            raise ValueError(f"{spec.name}: {table} corresponde a mais de uma tabela local no C")
    missing = set(game.values()) - set(found)
    if missing:
        raise ValueError(f"{spec.name}: sem %lo para {', '.join(sorted(missing))} no C")
    if len(set(found.values())) != len(found):
        raise ValueError(f"{spec.name}: duas tabelas do jogo caem na mesma tabela local do C")
    return found


def check_local_tables(obj: Object, spec: Spec) -> dict[str, tuple[int, int]]:
    """Confere que cada tabela local do objeto tem os mesmos deslocamentos da tabela do jogo."""
    found = _reference_pairs(obj, spec)
    for table, offsets in spec.tables:
        got = obj.local_table(*found[table], len(offsets))
        if got != list(offsets):
            index = next(i for i, (a, b) in enumerate(zip(offsets, got)) if a != b)
            shown = "ausente" if got[index] is None else f"+0x{got[index]:x}"
            raise ValueError(f"{spec.name}: tabela de saltos do C difere de {table}: entrada {index} "
                             f"jogo +0x{offsets[index]:x}, C {shown}")
    # Uma entrada a mais no C (switch com mais casos) não aparece na comparação acima.
    spans = sorted((found[table], len(offsets)) for table, offsets in spec.tables)
    used = {(shndx, offset + 4 * i) for (shndx, offset), count in spans for i in range(count)}
    for shndx in {s for (s, _o), _c in spans}:
        extra = [off for off, *_rest in obj.relocations(shndx) if (shndx, off) not in used]
        if extra:
            raise ValueError(f"{spec.name}: o C tem entradas de tabela de saltos além das do jogo "
                             f"(rodata +0x{min(extra):x})")
    return found


# ------------------------------------------------------------------ assembly do compilador
_RDATA = re.compile(r"^\s*\.(?:rdata|section\s+\.r(?:o)?data\b.*)\s*$")
_TEXT = re.compile(r"^\s*\.text\s*$")
_LOCAL_LABEL = re.compile(r"^(\$L\w+):\s*$")
_TABLE_WORD = re.compile(r"^\s*\.word\s+(\$L\w+)\s*$")
_ALIGN = re.compile(r"^\s*\.(?:align|p2align)\s+\d+\s*$")


def _local_table_blocks(lines: list[str]) -> list[tuple[int, int, str, int]]:
    """(primeira linha, última linha, rótulo, nº de entradas) de cada bloco `.rdata` .. `.text` que
    é só uma tabela de saltos."""
    out = []
    i = 0
    while i < len(lines):
        if not _RDATA.match(lines[i]):
            i += 1
            continue
        label, count, clean = None, 0, True
        j = i + 1
        while j < len(lines) and not _TEXT.match(lines[j]):
            line = lines[j].split("#", 1)[0]
            if m := _LOCAL_LABEL.match(line):
                clean = clean and label is None
                label = m.group(1)
            elif _TABLE_WORD.match(line):
                clean = clean and label is not None
                count += 1
            elif line.strip() and not _ALIGN.match(line):
                clean = False
            j += 1
        if clean and count and j < len(lines):
            out.append((i, j, label, count))
        i = j
    return out


def retarget_asm(asm_text: str, obj: Object, spec: Spec) -> str:
    """Assembly do C sem as tabelas locais e com os %hi/%lo nos `jtbl_` do jogo. `obj` é o objeto
    montado a partir de `asm_text` sem alteração (é nele que as tabelas são conferidas)."""
    found = check_local_tables(obj, spec)
    lines = asm_text.splitlines()
    blocks = _local_table_blocks(lines)
    # As tabelas aparecem na rodata do objeto na ordem em que o compilador as escreveu.
    offsets = sorted(found.values())
    if len(blocks) != len(offsets) or [b[3] for b in blocks] != [
            len(dict(spec.tables)[next(t for t, v in found.items() if v == off)]) for off in offsets]:
        raise ValueError(f"{spec.name}: tabelas de salto do assembly não correspondem às do objeto")
    names = {block[2]: next(t for t, v in found.items() if v == off) for block, off in zip(blocks, offsets)}
    removed = {i for first, last, _label, _count in blocks for i in range(first, last + 1)}
    token = re.compile("(?:" + "|".join(re.escape(label) for label in names) + r")(?![\w$])")
    out = [token.sub(lambda m: names[m.group(0)], line) for i, line in enumerate(lines) if i not in removed]
    return "\n".join(out) + "\n"


def check_retargeted(before: Object, after: Object, spec: Spec) -> None:
    """O objeto final tem que apontar para os `jtbl_` nas instruções do jogo e, fora disso, ter o
    mesmo código do objeto original."""
    got = {off: symbol["name"] for off, symbol, _kind, _word in after.text_relocations()
           if symbol["name"].startswith("jtbl_")}
    if got != dict(spec.refs):
        raise ValueError(f"{spec.name}: o objeto final não referencia os jtbl_ nas instruções do jogo")
    old, new = before.words(), after.words()
    if len(old) != len(new):
        raise ValueError(f"{spec.name}: tirar a tabela local mudou o tamanho do código")
    for i, (a, b) in enumerate(zip(old, new)):
        off = 4 * i
        if off in got:
            if b & 0xFFFF:
                raise ValueError(f"{spec.name}: adendo inesperado no %hi/%lo de {got[off]} (+0x{off:x})")
            a, b = a & 0xFFFF0000, b & 0xFFFF0000
        if a != b:
            raise ValueError(f"{spec.name}: tirar a tabela local mudou a instrução em +0x{off:x}")


def read_object(path: Path, function: str) -> Object:
    return Object(path.read_bytes(), function)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Aponta as tabelas de saltos da rodata para as funções em C.")
    ap.add_argument("--source", type=Path, required=True, help="rodata (já simbolizada)")
    ap.add_argument("--manifest", type=Path, required=True, help="jump_tables.json do relocatable_c.py")
    ap.add_argument("--output", type=Path, required=True)
    a = ap.parse_args(argv)
    specs, replaced = load_manifest(a.manifest.read_text(encoding="utf-8"))
    try:
        out = rewrite_rodata(a.source.read_text(encoding="utf-8"), specs, replaced)
    except ValueError as exc:
        raise SystemExit(str(exc))
    a.output.write_text(out, encoding="utf-8", newline="\n")
    print(f"tabelas de saltos apontadas para C: {sum(len(s.tables) for s in specs)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
