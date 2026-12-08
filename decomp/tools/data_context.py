"""Declarações de DADOS do cabeçalho de contexto do m2c (usado por known_prototypes.py).

Precedência por símbolo D_:
  1. `extern` dos .c casados;
  2. docs/ram/ram_map.tsv (endereço no início ou no meio do símbolo);
  3. dedução pelo conteúdo (infer_data_types), só confiança alta.

Um endereço do mapa NO MEIO de um símbolo vira um campo: o símbolo é declarado como
`struct Ram_D_x`, com os campos conhecidos em `f<deslocamento>` (o nome do mapa vai só no
comentário) e padding até o tamanho do símbolo (até o próximo rótulo). Há rótulos em endereço
ímpar: quando um campo não fica alinhado em relação ao início do símbolo, a struct sai sob
`#pragma pack(1)` (que o m2c respeita). Campo sobreposto a outro fica fora e vai para o relatório. Um único valor no
início, num símbolo que não passa dele em mais de 3 bytes, vira `extern` escalar.

Só biblioteca padrão do Python.
"""
from __future__ import annotations

import bisect
import re
from pathlib import Path

import infer_data_types as infer_mod

# tipo -> (tamanho, é float, sinal: True/False/None = qualquer)
TYPES = {
    "u8": (1, False, False), "s8": (1, False, True), "u16": (2, False, False), "s16": (2, False, True),
    "u32": (4, False, False), "s32": (4, False, True), "u64": (8, False, False), "s64": (8, False, True),
    "f32": (4, True, None), "f64": (8, True, None),
}
C_SPELLING = {
    "char": (1, False, None), "signed char": (1, False, True), "unsigned char": (1, False, False),
    "short": (2, False, True), "unsigned short": (2, False, False), "int": (4, False, True),
    "signed int": (4, False, True), "unsigned int": (4, False, False), "unsigned": (4, False, False),
    "long": (8, False, True), "unsigned long": (8, False, False), "long long": (8, False, True),
    "unsigned long long": (8, False, False), "float": (4, True, None), "double": (8, True, None), **TYPES,
}


def load_tsv(path: Path) -> list[dict]:
    if not path.is_file():
        return []
    lines = path.read_text(encoding="utf-8").splitlines()
    head = lines[0].split("\t")
    return [dict(zip(head, ln.split("\t"))) for ln in lines[1:] if ln.strip()]


def comment(text: str) -> str:
    return "/* " + text.replace("*/", "* /").replace("/*", "/ *") + " */"


def type_info(typ: str):
    return (4, False, False) if typ.endswith("*") else TYPES[typ]


def declare(typ: str, name: str) -> str:
    """`typ` do TSV + nome -> declarador C."""
    if typ.endswith("*"):
        base = typ[:-1].strip()
        return f"{'struct Actor' if base == 'Actor' else base} *{name}"
    return f"{typ} {name}"


# ----------------------------------------------------------------------------
# struct Actor
# ----------------------------------------------------------------------------
def actor_fields(rows: list[dict]) -> list[dict]:
    out, end = [], 0
    for r in sorted(rows, key=lambda r: int(r["deslocamento"], 16)):
        off = int(r["deslocamento"], 16)
        size = type_info(r["tipo"])[0]
        if off < end or off % size:
            raise ValueError(f"campo do ator sobreposto ou desalinhado: 0x{off:X}")
        out.append({"off": off, "size": size, "type": r["tipo"], "name": r["nome"], "desc": r["descricao"]})
        end = off + size
    return out


def render_actor(rows: list[dict]) -> list[str]:
    fields = actor_fields(rows)
    if not fields:
        return []
    lines = [comment("Ator (personagem/inimigo), de docs/ram/actor_layout.tsv; tamanho real desconhecido."),
             "struct Actor {"]
    pos = 0
    for f in fields:
        if f["off"] > pos:
            lines.append(f"    char pad_{pos:03X}[0x{f['off'] - pos:X}];")
        note = f"0x{f['off']:03X}: {f['desc']}"
        lines.append(f"    {declare(f['type'], f['name'])}; {comment(note)}")
        pos = f["off"] + f["size"]
    if pos % 4:
        lines.append(f"    char pad_{pos:03X}[0x{4 - pos % 4:X}];")
    lines.append("};")
    return lines


# ----------------------------------------------------------------------------
# Layout das structs locais (para sugerir quais são o ator)
# ----------------------------------------------------------------------------
def struct_layout(text: str, structs: dict[str, str], depth: int = 0):
    """Texto `struct N { ... };` emitido -> (campos [(off, size, float, nome, tipo)], tamanho, alinhamento)."""
    body = text[text.index("{") + 1:text.rindex("}")]
    fields, pos, align = [], 0, 1
    for decl in filter(None, (d.strip() for d in body.split(";"))):
        m = re.match(r"((?:(?:const|volatile|unsigned|signed|struct|union)\s+)*[A-Za-z_]\w*(?:\s+(?:long|int))*)\s*(.*)", decl)
        if not m or m.group(1).startswith("union") or depth > 4:
            raise ValueError("campo não analisável")
        base = re.sub(r"\b(const|volatile)\s+", "", m.group(1))
        for d in re.split(r",(?![^()]*\))", m.group(2)):
            name = re.search(r"[A-Za-z_]\w*", d)
            count = 1
            for n in re.findall(r"\[([0-9a-fA-FxX]*)\]", d):
                count *= int(n or "0", 0)
            if "*" in d:
                size, al, flt = 4, 4, False
            elif base in C_SPELLING:
                size, al, flt = C_SPELLING[base][0], C_SPELLING[base][0], C_SPELLING[base][1]
            else:
                inner = structs.get(base.split()[-1])
                if inner is None:
                    raise ValueError("tipo desconhecido")
                _, size, al = struct_layout(inner, structs, depth + 1)
                flt = False
            pos = (pos + al - 1) // al * al
            align = max(align, al)
            fields.append((pos, size * count, flt, name.group() if name else "", base))
            pos += size * count
    return fields, (pos + align - 1) // align * align, align


def is_padding(field) -> bool:
    off, size, _, name, base = field
    return base in ("char", "u8", "s8", "unsigned char", "signed char") and bool(re.match(r"(pad|p\d|p$|_)", name))


def actor_suggestions(actor_rows: list[dict], structs: dict[str, str]) -> list[str]:
    known = {f["off"]: f for f in actor_fields(actor_rows)}
    out = []
    for name, text in sorted(structs.items()):
        try:
            fields, _, _ = struct_layout(text, structs)
        except (ValueError, RecursionError):
            continue
        real = [f for f in fields if not is_padding(f)]
        hits = [f for f in real
                if f[0] in known and known[f[0]]["size"] == f[1] and (known[f[0]]["type"] == "f32") == f[2]]
        if real and (len(hits) >= 3 or (len(hits) == len(real) and (len(hits) >= 2 or hits[0][0] >= 0x180))):
            pairs = ", ".join(f"{h[3]}@0x{h[0]:X}={known[h[0]]['name']}" for h in hits)
            out.append(f"{name}: {len(hits)}/{len(real)} campos coincidem ({pairs})")
    return out


# ----------------------------------------------------------------------------
# Externs
# ----------------------------------------------------------------------------
def c_type_of(text: str, name: str):
    """Tipo de um `extern` já renderizado: (escalar|None, é_vetor)."""
    head, _, tail = text.partition(name)
    base = re.sub(r"\b(const|volatile)\b", "", head).strip()
    array = tail.strip().startswith("[")
    if "*" in head or "(" in head:
        return (4, False, False), array
    return C_SPELLING.get(" ".join(base.split())), array


def compare_with_c(text: str, name: str, offset: int, entry: dict) -> str | None:
    """None se o `extern` do .c concorda com a entrada do mapa; senão, o motivo."""
    info, array = c_type_of(text, name)
    if info is None:
        return "tipo composto no .c"
    size, flt, sign = type_info(entry["tipo"])
    if not array and offset >= info[0]:
        return "campo do mapa fora do escalar do .c"
    if info[0] != size or info[1] != flt:
        return "tamanho ou classe diferente"
    if None not in (info[2], sign) and info[2] != sign and not entry["tipo"].endswith("*"):
        return "sinal diferente"
    return None


def group_by_symbol(ram_rows: list[dict], symbols: list[dict]):
    starts = [s["addr"] for s in symbols]
    grouped, outside = {}, []
    for r in ram_rows:
        addr = int(r["endereco"], 16)
        i = bisect.bisect_right(starts, addr) - 1
        if i < 0 or addr >= symbols[i]["end"] or not symbols[i]["name"].startswith("D_"):
            outside.append(r)
            continue
        grouped.setdefault(symbols[i]["name"], (symbols[i], []))[1].append((addr - symbols[i]["addr"], r))
    return grouped, outside


def entry_comment(r: dict) -> str:
    flag = " [hipotese]" if r["confianca"] == "hipotese" else ""
    return f"{r['nome']}{flag}: {r['descricao']}"


def render_map_symbol(sym: dict, entries: list, report: dict):
    """(linhas de struct, linha do extern) para um símbolo só coberto pelo mapa."""
    name = sym["name"]
    fields, pos, packed = [], 0, False
    for off, r in sorted(entries, key=lambda e: (e[0], e[1]["confianca"] == "hipotese")):
        size = type_info(r["tipo"])[0]
        if off < pos:
            report["sobrepostos"].append(f"{r['endereco']} {r['nome']}: dentro do campo anterior de {name}")
            continue
        if off % size:
            packed = True
            report["desalinhados"].append(f"{r['endereco']} {r['nome']}: {r['tipo']} desalinhado em {name} (pack)")
        fields.append((off, size, declare(r["tipo"], f"f{off:X}"), r))
        pos = off + size
    total = max(sym["end"] - sym["addr"], pos)
    off, size, _, r = fields[0]
    if len(fields) == 1 and off == 0 and total - size < 4:
        return [], f"extern {declare(r['tipo'], name)}; {comment(entry_comment(r))}"
    lines, pos = [f"struct Ram_{name} {{"], 0
    for off, size, decl, row in fields:
        if off > pos:
            lines.append(f"    char pad{pos:X}[0x{off - pos:X}];")
        lines.append(f"    {decl}; {comment(entry_comment(row))}")
        pos = off + size
    if total > pos:
        lines.append(f"    char pad{pos:X}[0x{total - pos:X}];")
    lines.append("};")
    if packed:
        lines = ["#pragma pack(1)", *lines, "#pragma pack()"]
    first = fields[0][3]["nome"]
    more = f" e mais {len(fields) - 1} campo(s)" if len(fields) > 1 else ""
    return lines, f"extern struct Ram_{name} {name}; {comment(first + more)}"


def build(c_data: dict[str, str], c_declared: set[str], structs: dict[str, str],
          ram_dir: Path | None, asm_dir: Path | None) -> dict:
    """c_data: {nome: declaração emitida dos .c}; c_declared: todo D_ com `extern` em algum .c."""
    ram_rows = load_tsv(ram_dir / "ram_map.tsv") if ram_dir else []
    actor_rows = load_tsv(ram_dir / "actor_layout.tsv") if ram_dir else []
    have_asm = asm_dir is not None and (asm_dir / "data" / "cod").is_dir()
    symbols = infer_mod.load_symbols(asm_dir) if have_asm else []
    report = {"conflitos": [], "sobrepostos": [], "desalinhados": [], "fora_de_simbolo": [], "mapa_no_lugar_do_c": [],
              "deducoes": [], "sugestoes_actor": actor_suggestions(actor_rows, structs)}
    grouped, outside = group_by_symbol(ram_rows, symbols)
    report["fora_de_simbolo"] = [f"{r['endereco']} {r['nome']}" for r in outside]

    types, externs, c_comments = render_actor(actor_rows), {}, {}
    counts = {"mapa": 0, "deduzidos": 0}
    for name, (sym, entries) in sorted(grouped.items()):
        if name in c_data:
            notes = []
            for off, r in entries:
                reason = compare_with_c(c_data[name], name, off, r)
                if reason:
                    report["conflitos"].append(f"{name}+0x{off:X} {r['nome']}: .c `{c_data[name]}` vs mapa "
                                               f"{r['tipo']} ({reason}); vale o .c")
                notes.append(f"+0x{off:X} {entry_comment(r)}" if off else entry_comment(r))
            c_comments[name] = comment(notes[0] if len(notes) == 1 else
                                       "; ".join(n.split(": ")[0] for n in notes))
            continue
        if name in c_declared:
            report["mapa_no_lugar_do_c"].append(f"{name}: `extern` dos .c divergentes ou omitidos; valeu o mapa")
        lines, ext = render_map_symbol(sym, entries, report)
        types += lines
        externs[name] = ext
        counts["mapa"] += 1

    if have_asm:
        functions = infer_mod.load_functions(asm_dir)
        for sym in symbols:
            name = sym["name"]
            if not name.startswith("D_") or name in c_declared or name in c_data or name in grouped:
                continue
            r = infer_mod.infer(sym["items"], functions)
            if not r:
                continue
            report["deducoes"].append(f"{name}\t{r['kind']}\t{r['confidence']}")
            if r["confidence"] == "alta":
                externs[name] = f"extern {r['decl'].replace('{n}', name)}; /* deduzido */"
                counts["deduzidos"] += 1
    return {"types": types, "externs": externs, "c_comments": c_comments, "report": report, "counts": counts}


def format_report(report: dict) -> str:
    out = []
    for key, items in report.items():
        out.append(f"## {key} ({len(items)})")
        out += items
        out.append("")
    return "\n".join(out)
