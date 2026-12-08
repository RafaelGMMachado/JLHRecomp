#!/usr/bin/env python3
"""Gera decomp/include/known_functions.h: assinaturas das funções já casadas.

O cabeçalho serve de contexto para o m2c (`--context`): quem chama uma função casada
passa a ter os argumentos e o retorno tipados. Ele NÃO entra no build (nenhum .c o inclui).

Fontes: os .c de decomp/src listados em decomp/src/functions.tsv.
  * DEFINIÇÃO de função num .c casado: vale mais que qualquer `extern` dos outros.
  * `extern` de função/dado: só vale se todos os `extern` (sem definição) concordam;
    divergência não emite nada e é contada no relatório.
  * struct/typedef locais viram `Nome__<arquivo>` (único por arquivo de origem). Tipo que
    não dá para incluir com segurança vira `void *` (ponteiro) ou a declaração é omitida.

Dados (ver data_context.py): comentários e `extern` a partir de docs/ram/ram_map.tsv, a
`struct Actor` de docs/ram/actor_layout.tsv e deduções pelo conteúdo de decomp/asm/data.

Uso:
  python decomp/tools/known_prototypes.py            # regrava o cabeçalho
  python decomp/tools/known_prototypes.py --report ARQ   # conflitos, deduções e sugestões
  python decomp/tools/known_prototypes.py --check    # falha se estiver desatualizado

Só biblioteca padrão do Python.
"""
from __future__ import annotations

import argparse
import ast
import hashlib
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_context  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
DEFAULT_SRC = REPO / "decomp" / "src"
DEFAULT_OUT = REPO / "decomp" / "include" / "known_functions.h"
DEFAULT_RAM = REPO / "docs" / "ram"
DEFAULT_ASM = REPO / "decomp" / "asm"

# Iguais ao prelúdio do m2c (c_types.add_builtin_typedefs).
BASE_TYPEDEFS = [
    ("u8", "unsigned char"),
    ("s8", "char"),
    ("u16", "unsigned short"),
    ("s16", "short"),
    ("u32", "unsigned int"),
    ("s32", "int"),
    ("u64", "unsigned long long"),
    ("s64", "long long"),
    ("f32", "float"),
    ("f64", "double"),
]
BASE_NAMES = {n for n, _ in BASE_TYPEDEFS}
# Definição local de um typedef base só é ignorada se for equivalente ao do cabeçalho.
BASE_EQUIV = {
    "u8": {"unsigned char"}, "s8": {"signed char", "char"},
    "u16": {"unsigned short", "unsigned short int"}, "s16": {"short", "short int", "signed short"},
    "u32": {"unsigned int", "unsigned"}, "s32": {"int", "signed int", "signed"},
    "u64": {"unsigned long long", "unsigned long"}, "s64": {"long long", "long"},
    "f32": {"float"}, "f64": {"double"},
}
SPEC_KW = {
    "void", "char", "short", "int", "long", "float", "double", "signed", "unsigned",
}
QUAL_KW = {"const", "volatile"}
TAG_KW = {"struct", "union", "enum"}
REJECT_KW = {"__attribute__", "asm", "__asm__", "inline", "__inline", "__inline__",
             "register", "static", "_Bool", "__int128"}

TOKEN_RE = re.compile(
    r"""\s+|(?P<id>[A-Za-z_][A-Za-z_0-9]*)|(?P<num>0[xX][0-9A-Fa-f]+[uUlL]*|\d+\.?\d*(?:[eE][+-]?\d+)?[fFuUlL]*)"""
    r"""|(?P<str>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')|(?P<p>\.\.\.|.)""",
    re.S,
)
COMMENT_RE = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", re.S)


FAILED = object()
IN_PROGRESS = object()


class Unsupported(Exception):
    pass


def strip_comments(text: str) -> str:
    def rep(m):
        s = m.group(0)
        return " " if s.startswith("/") else s
    return COMMENT_RE.sub(rep, text)


def strip_preproc(text: str) -> str:
    text = text.replace("\\\r\n", " ").replace("\\\n", " ")
    return "\n".join("" if ln.lstrip().startswith("#") else ln for ln in text.splitlines())


def tokenize(text: str) -> list[str]:
    toks = []
    for m in TOKEN_RE.finditer(text):
        if m.lastgroup:
            toks.append(m.group())
    return toks


def is_id(t: str) -> bool:
    return bool(re.match(r"[A-Za-z_]", t))


def match_close(toks: list[str], i: int, o: str, c: str) -> int:
    d = 0
    for j in range(i, len(toks)):
        if toks[j] == o:
            d += 1
        elif toks[j] == c:
            d -= 1
            if d == 0:
                return j
    raise Unsupported("delimitador sem fechamento")


def split_top(toks: list[str], sep: str = ",") -> list[list[str]]:
    out, cur, d = [], [], 0
    for t in toks:
        if t in "([{":
            d += 1
        elif t in ")]}":
            d -= 1
        if t == sep and d == 0:
            out.append(cur)
            cur = []
        else:
            cur.append(t)
    out.append(cur)
    return out


# ----------------------------------------------------------------------------
# Itens de nível superior
# ----------------------------------------------------------------------------
def top_items(toks: list[str]):
    """Divide em itens: ('def', tokens_antes_do_corpo) ou ('decl', tokens_sem_';')."""
    items, cur, i = [], [], 0
    while i < len(toks):
        t = toks[i]
        if t == "{":
            j = match_close(toks, i, "{", "}")
            if cur and cur[-1] == ")" and "=" not in cur and cur[0] != "typedef":
                items.append(("def", cur))
                cur = []
                i = j + 1
                if i < len(toks) and toks[i] == ";":
                    i += 1
                continue
            cur.extend(toks[i:j + 1])
            i = j + 1
            continue
        if t == ";":
            if cur:
                items.append(("decl", cur))
            cur = []
        else:
            cur.append(t)
        i += 1
    return items


# ----------------------------------------------------------------------------
# Escopo local de um arquivo
# ----------------------------------------------------------------------------
class LocalTypes:
    """Tipos (struct/union/enum tags e typedefs) definidos num .c, já renomeados."""

    def __init__(self, stem: str):
        self.stem = stem
        self.tags: dict[str, dict] = {}      # tag original -> def
        self.tdefs: dict[str, dict] = {}     # typedef original -> def
        self.order: list[dict] = []          # definições na ordem do arquivo
        self.bad: set[tuple[str, str]] = set()   # (kind, orig) que não dá para emitir

    def new_name(self, n: str) -> str:
        return f"{n}__{self.stem}"


def const_expr(toks: list[str]) -> str:
    """Avalia expressão numérica simples ([0xB8 - 0x48]); senão devolve verbatim se segura."""
    s = " ".join(toks)
    if not s:
        return ""
    if re.fullmatch(r"[0-9xXa-fA-F+\-*/%()<>& |^~ uUlL]+", s) and not re.search(r"[A-Za-z_]", re.sub(r"0[xX][0-9a-fA-F]+|[0-9]+[uUlL]*", "", s)):
        expr = re.sub(r"(\d)[uUlL]+\b", r"\1", s).replace("/", "//")
        try:
            tree = ast.parse(expr, mode="eval")
            ok = all(isinstance(n, (ast.Expression, ast.BinOp, ast.UnaryOp, ast.Constant,
                                    ast.Add, ast.Sub, ast.Mult, ast.FloorDiv, ast.Mod,
                                    ast.LShift, ast.RShift, ast.BitAnd, ast.BitOr, ast.BitXor,
                                    ast.USub, ast.UAdd, ast.Invert)) for n in ast.walk(tree))
            if ok:
                v = eval(compile(tree, "<c>", "eval"), {"__builtins__": {}})
                if isinstance(v, int) and v >= 0:
                    return str(v)
        except Exception:
            pass
    raise Unsupported("expressão de tamanho não constante")


def render_specs(toks: list[str], lt: LocalTypes, resolve, need_ptr: bool):
    """Consome os especificadores de tipo no início de `toks`.

    Devolve (tokens_renderizados, fim_dos_specs, tipos_locais_usados, trocou_void).
    `resolve(kind, name)` -> nome renomeado, 'VOID' (trocar por void) ou None (indefinido).
    """
    out, i, used, swapped, seen = [], 0, [], False, False
    while i < len(toks):
        t = toks[i]
        if t in REJECT_KW:
            raise Unsupported(t)
        if t in QUAL_KW:
            out.append(t)
        elif t in SPEC_KW:
            out.append(t)
            seen = True
        elif t in TAG_KW:
            if i + 1 >= len(toks) or not is_id(toks[i + 1]):
                raise Unsupported("tag anônima em assinatura")
            r = resolve("tag", toks[i + 1])
            if r == "VOID":
                if not need_ptr:
                    raise Unsupported("tag indefinida por valor")
                out.append("void")
                swapped = True
            else:
                out.extend([t, r])
                used.append(("tag", toks[i + 1]))
            seen = True
            i += 1
        elif is_id(t) and not seen:
            r = resolve("typedef", t)
            if r is None:
                r = "VOID"
            if r == "VOID":
                if not need_ptr:
                    raise Unsupported(f"tipo indefinido por valor: {t}")
                out.append("void")
                swapped = True
            else:
                out.append(r)
                if t not in BASE_NAMES or r != t:
                    used.append(("typedef", t))
            seen = True
        else:
            break
        i += 1
    if not seen:
        raise Unsupported("sem tipo")
    return out, i, used, swapped


def decl_name_pos(toks: list[str]) -> int | None:
    """Posição do nome num declarador (após os specs): `* name ...` ou `( * name ) (...)`."""
    i = 0
    while i < len(toks) and toks[i] in ("*", "const", "volatile"):
        i += 1
    if i < len(toks) and is_id(toks[i]) and toks[i] not in SPEC_KW | QUAL_KW | TAG_KW:
        return i
    if i < len(toks) and toks[i] == "(":
        j = i + 1
        while j < len(toks) and toks[j] in ("*", "const"):
            j += 1
        if j < len(toks) and is_id(toks[j]) and j + 1 < len(toks) and toks[j + 1] == ")":
            return j
    return None


def render_tail(toks: list[str], lt, resolve, depth: int = 0):
    """Declarador após os specs: renomeia listas de parâmetros aninhadas e normaliza arrays."""
    out, i, used, swapped = [], 0, [], 0
    while i < len(toks):
        t = toks[i]
        if t == "[":
            j = match_close(toks, i, "[", "]")
            inner = toks[i + 1:j]
            out.extend(["[", const_expr(inner), "]"] if inner else ["[", "]"])
            i = j + 1
        elif t == "(" and i > 0 and toks[i - 1] in (")",) or (t == "(" and i > 0 and is_id(toks[i - 1]) and toks[i - 1] not in SPEC_KW):
            j = match_close(toks, i, "(", ")")
            plist, u, s = render_params(toks[i + 1:j], lt, resolve, depth + 1)
            out.extend(["("] + plist + [")"])
            used += u
            swapped += s
            i = j + 1
        else:
            out.append(t)
            i += 1
    return out, used, swapped


def render_params(toks: list[str], lt, resolve, depth: int = 0):
    if not toks:
        return [], [], 0
    if toks == ["void"]:
        return ["void"], [], 0
    parts, used, swapped = [], [], 0
    for n, p in enumerate(split_top(toks)):
        if p == ["..."]:
            parts.append(["..."])
            continue
        if not p:
            raise Unsupported("parâmetro vazio")
        # `need_ptr` depende do declarador: calcula pelo texto restante.
        _, k, _, _ = _specs_probe(p, lt)
        rest = p[k:]
        need_ptr = "*" in rest or "[" in rest
        sp, k, u, s = render_specs(p, lt, resolve, need_ptr)
        rest = p[k:]
        pos = decl_name_pos(rest)
        if pos is not None and rest[pos] != "(":
            rest = rest[:pos] + [f"a{n}"] + rest[pos + 1:]
        elif pos is not None:
            rest = rest[:pos] + [f"a{n}"] + rest[pos + 1:]
        tl, u2, s2 = render_tail(rest, lt, resolve, depth)
        parts.append(sp + tl)
        used += u + u2
        swapped += int(s) + s2
    out = []
    for n, p in enumerate(parts):
        if n:
            out.append(",")
        out.extend(p)
    return out, used, swapped


def _specs_probe(p, lt):
    return render_specs(p, lt, lambda kind, name: name if kind == "typedef" and name in BASE_NAMES else "VOID", True)


# ----------------------------------------------------------------------------
# Extração por arquivo
# ----------------------------------------------------------------------------
def parse_type_def(item: list[str], lt: LocalTypes):
    """Registra struct/union/enum/typedef locais de um item `decl`."""
    typedef = item[0] == "typedef"
    body = item[1:] if typedef else item
    # tag com corpo
    tag_name = None
    tag_def = None
    for k, t in enumerate(body):
        if t in TAG_KW:
            name = body[k + 1] if k + 1 < len(body) and is_id(body[k + 1]) else None
            b = k + 2 if name else k + 1
            if b < len(body) and body[b] == "{":
                e = match_close(body, b, "{", "}")
                tag_name = name
                tag_def = {"kw": t, "name": name, "body": body[b + 1:e], "end": e}
            break
    if tag_def and not typedef:
        if tag_def["name"] and tag_def["end"] == len(body) - 1:
            d = {"kind": "tag", "orig": tag_def["name"], "kw": tag_def["kw"], "body": tag_def["body"]}
            lt.tags[d["orig"]] = d
            lt.order.append(d)
        return
    if not typedef:
        return
    # typedef: declaradores depois dos specs
    if tag_def:
        after = body[tag_def["end"] + 1:]
        specs_before = body[:tag_def["end"] + 1]
        if tag_def["name"]:
            d = {"kind": "tag", "orig": tag_def["name"], "kw": tag_def["kw"], "body": tag_def["body"]}
            lt.tags[d["orig"]] = d
            lt.order.append(d)
            spec_ref = [tag_def["kw"], tag_def["name"]]
        else:
            spec_ref = None
        decls = split_top(after)
        anon = tag_def
    else:
        decls, anon, spec_ref = None, None, None
    if decls is None:
        # typedef sem corpo: specs + declaradores
        base = body
        # specs: tudo até o primeiro declarador; usa render_specs com resolve tolerante
        try:
            _, k, _, _ = render_specs(base, lt, lambda kind, name: name, True)
        except Unsupported:
            return
        specs, rest = base[:k], base[k:]
        for dcl in split_top(rest):
            _add_typedef(lt, specs, dcl, None)
        return
    for dcl in decls:
        _add_typedef(lt, spec_ref, dcl, anon if spec_ref is None else None)


def _add_typedef(lt, specs, dcl, anon):
    pos = decl_name_pos(dcl)
    if pos is None:
        return
    name = dcl[pos]
    d = {"kind": "typedef", "orig": name, "specs": specs, "decl": dcl, "pos": pos, "anon": anon}
    lt.tdefs[name] = d
    lt.order.append(d)


class FileInfo:
    def __init__(self, stem):
        self.stem = stem
        self.lt = LocalTypes(stem)
        self.defs: list[dict] = []      # funções definidas (não static)
        self.externs: list[dict] = []   # extern/protótipo de função ou dado


def parse_file(path: Path) -> FileInfo:
    text = strip_preproc(strip_comments(path.read_text(encoding="utf-8", errors="replace")))
    toks = tokenize(text)
    fi = FileInfo(path.stem)
    items = top_items(toks)
    fi.items = items
    # 1) tipos
    for kind, it in items:
        if kind == "decl":
            parse_type_def(it, fi.lt)
    mark_bad_types(fi)
    # 2) funções e dados
    for kind, it in items:
        if it[0] in ("asm", "__asm__"):
            continue  # asm("...") de nível superior: não é declaração
        if kind == "def":
            fi.defs.append({"toks": it})
        elif it[0] == "extern":
            fi.externs.append({"toks": it[1:]})
        elif it[0] not in ("typedef", "static") and it[0] not in TAG_KW or (it[0] in TAG_KW and "(" in it):
            if "(" in it and "=" not in it and "{" not in it:
                fi.externs.append({"toks": it})   # protótipo sem `extern`
    return fi


def mark_bad_types(fi: FileInfo):
    """Marca tipos locais que não dá para emitir (ponto fixo: um ruim contamina quem o usa)."""
    lt = fi.lt
    changed = True
    while changed:
        changed = False
        for d in lt.order:
            key = (d["kind"] if d["kind"] == "typedef" else "tag", d["orig"])
            if key in lt.bad:
                continue
            try:
                render_type_def(d, fi)
            except Unsupported:
                lt.bad.add(key)
                changed = True


def local_resolver(fi: FileInfo):
    lt = fi.lt

    def resolve(kind, name):
        if (kind, name) in lt.bad:
            return "VOID"
        if kind == "typedef":
            if name in lt.tdefs:
                d = lt.tdefs[name]
                if name in BASE_NAMES and _base_equiv(lt, d):
                    return name
                return lt.new_name(name)
            if name in BASE_NAMES:
                return name
            return None
        if name in lt.tags:
            return lt.new_name(name)
        return "VOID"

    return resolve


def _base_equiv(lt, d):
    if d["anon"] is not None or d["specs"] is None:
        return False
    if d["decl"] != [d["orig"]]:
        return False
    return " ".join(d["specs"]) in BASE_EQUIV[d["orig"]]


def split_decl(toks: list[str], fi: FileInfo):
    """toks (sem extern/;) -> lista de (specs_tokens, declarador) já com resolver aplicado."""
    resolve = local_resolver(fi)
    _, k, _, _ = _specs_probe(toks, fi.lt)
    return [(toks[:k], d) for d in split_top(toks[k:])], toks[:k]


def build_signature(toks: list[str], fi: FileInfo, is_def: bool):
    """Devolve lista de dicts {name, kind('func'|'data'), text, key, used, swapped}."""
    res = []
    resolve = local_resolver(fi)
    # especificadores
    _, k, _, _ = _specs_probe(toks, fi.lt)
    spec_toks = toks[:k]
    for dcl in split_top(toks[k:]):
        pos = decl_name_pos(dcl)
        if pos is None:
            raise Unsupported("declarador desconhecido")
        name = dcl[pos]
        after = dcl[pos + 1:]
        is_func = bool(after) and after[0] == "(" and dcl[pos - 1:pos] != ["("] if pos else bool(after) and after[0] == "("
        fn_ptr_var = dcl[0] == "("
        need_ptr = "*" in dcl or "[" in dcl
        sp, _, used, swapped = render_specs(spec_toks, fi.lt, resolve, need_ptr)
        if is_func and not fn_ptr_var:
            j = match_close(after, 0, "(", ")")
            if j != len(after) - 1:
                raise Unsupported("função retornando algo complexo")
            plist = after[1:j]
            if not plist and not is_def:
                res.append({"name": name, "kind": "noinfo"})
                continue
            if not plist:
                plist = ["void"]
            ptoks, u2, s2 = render_params(plist, fi.lt, resolve)
            text_toks = sp + dcl[:pos] + [name, "("] + ptoks + [")"]
            kind = "func"
            used += u2
            swapped = int(swapped) + s2
        else:
            if is_def:
                raise Unsupported("definição inesperada")
            tl, u2, s2 = render_tail(dcl[:pos] + [name] + after if not fn_ptr_var else dcl, fi.lt, resolve)
            text_toks = sp + tl
            kind = "data"
            used += u2
            swapped = int(swapped) + s2
        text = join_tokens(text_toks)
        res.append({"name": name, "kind": kind, "text": text, "used": used,
                    "swapped": int(swapped), "stem": fi.stem})
    return res


def join_tokens(toks: list[str]) -> str:
    out = ""
    for t in toks:
        if not out:
            out = t
        elif t in (",", ")", "]", ";") or out[-1] in "([" or t in ("[", "("):
            out += t if not (t == "(" and (out[-1].isalnum() or out[-1] == "_") and False) else t
        elif out[-1] == "*" or (t == "*" and out[-1] == "*"):
            out += t
        else:
            out += " " + t
    out = re.sub(r",(?=\S)", ", ", out)
    return out


# ----------------------------------------------------------------------------
# Tipos emitidos
# ----------------------------------------------------------------------------
def render_type_def(d: dict, fi: FileInfo):
    """Texto C da definição do tipo local `d` ou Unsupported. Devolve (texto, deps)."""
    lt = fi.lt
    resolve = local_resolver(fi)
    if d["kind"] == "tag":
        body, deps = render_body(d["body"], fi)
        name = lt.new_name(d["orig"])
        return f"{d['kw']} {name} {{ {body} }};", deps
    # typedef
    pos, dcl = d["pos"], d["decl"]
    name = lt.new_name(d["orig"])
    if d["anon"] is not None:
        a = d["anon"]
        body, deps = render_body(a["body"], fi)
        spec = f"{a['kw']} {{ {body} }}"
        rest = dcl[:pos] + [name] + dcl[pos + 1:]
        if len(rest) != 1:
            raise Unsupported("typedef anônimo complexo")
        return f"typedef {spec} {name};", deps
    specs = d["specs"]
    _, _, _, _ = _specs_probe(specs, lt) if specs else (0, 0, 0, 0)
    need_ptr = "*" in dcl
    sp, _, used, swapped = render_specs(specs, lt, resolve, need_ptr)
    rest = dcl[:pos] + [name] + dcl[pos + 1:]
    tl, u2, s2 = render_tail(rest, lt, resolve)
    deps = used + u2
    return f"typedef {join_tokens(sp + tl)};", deps


def render_body(body: list[str], fi: FileInfo):
    lt = fi.lt
    if any(t in REJECT_KW or t == ":" for t in body):
        raise Unsupported("construção não suportada em struct")
    fields, deps = [], []
    resolve = local_resolver(fi)

    def strict(kind, name):
        r = resolve(kind, name)
        if r is None or r == "VOID":
            raise Unsupported(f"tipo indefinido em campo: {name}")
        return r

    for f in split_top(body, ";"):
        if not f:
            continue
        if "{" in f:
            raise Unsupported("struct aninhada inline")
        sp, k, used, _ = render_specs(f, lt, strict, False)
        outs = []
        for dcl in split_top(f[k:]):
            tl, u2, _ = render_tail(dcl, lt, strict)
            used = used + u2
            outs.append(join_tokens(tl))
        if not outs or not all(outs):
            raise Unsupported("campo sem declarador")
        fields.append(f"{join_tokens(sp)} {', '.join(outs)};")
        deps += used
    return " ".join(fields), deps


# ----------------------------------------------------------------------------
# Geração
# ----------------------------------------------------------------------------
def load_matched(src: Path) -> list[Path]:
    tsv = src / "functions.tsv"
    files = []
    for ln in tsv.read_text(encoding="utf-8").splitlines():
        cols = ln.split("\t")
        if len(cols) >= 4 and cols[3].endswith(".c"):
            p = src / cols[3]
            if p.is_file():
                files.append(p)
    return sorted(set(files), key=lambda p: p.name)


def canon_key(sig: dict, fi: FileInfo) -> str:
    """Chave de comparação: texto sem nomes de parâmetro, tipos locais pelo hash do corpo."""
    txt = sig["text"]
    suffix = f"__{fi.stem}"
    def rep(m):
        n = m.group(0)
        if n.endswith(suffix):
            orig = n[: -len(suffix)]
            d = fi.lt.tags.get(orig) or fi.lt.tdefs.get(orig)
            if d is not None:
                h = hashlib.sha1(" ".join(map(str, d.get("body") or d.get("decl") or [])).encode()).hexdigest()[:8]
                return f"@{h}"
        return n
    txt = re.sub(r"[A-Za-z_][A-Za-z_0-9]*", rep, txt)
    txt = re.sub(r"\ba\d+\b", "_", txt)
    return txt


def generate(src: Path):
    files = load_matched(src)
    funcs: dict[str, dict] = {}      # definições
    externs: dict[str, list[dict]] = {}
    fis: dict[str, FileInfo] = {}
    stats = Counter()
    for p in files:
        fi = parse_file(p)
        fis[fi.stem] = fi
        for d in fi.defs:
            try:
                for s in build_signature(d["toks"], fi, True):
                    if s["kind"] != "func":
                        continue
                    if s["name"] in funcs:
                        stats["def_duplicada"] += 1
                        continue
                    s["fi"] = fi
                    funcs[s["name"]] = s
            except Unsupported:
                stats["omitidas_definicao"] += 1
        for e in fi.externs:
            try:
                sigs = build_signature(e["toks"], fi, False)
            except Unsupported:
                stats["omitidas_extern"] += 1
                continue
            for s in sigs:
                if s["kind"] == "noinfo":
                    stats["extern_sem_info"] += 1
                    continue
                s["fi"] = fi
                externs.setdefault(s["name"], []).append(s)
    chosen: dict[str, dict] = dict(funcs)
    conflicts = []
    for name, lst in externs.items():
        if name in funcs:
            continue
        keys = {canon_key(s, s["fi"]) for s in lst}
        kinds = {s["kind"] for s in lst}
        if len(keys) > 1 or len(kinds) > 1:
            conflicts.append(name)
            continue
        chosen[name] = sorted(lst, key=lambda s: s["stem"])[0]
    # tipos necessários (fecho transitivo por arquivo)
    need: dict[tuple[str, str], dict] = {}   # (stem, orig) -> def
    dropped = {}
    emitted_types = {}

    def add_type(fi, kind, orig, stack=()):
        d = fi.lt.tdefs.get(orig) if kind == "typedef" else fi.lt.tags.get(orig)
        if d is None:
            return True  # base type
        key = (fi.stem, kind, orig)
        if key in emitted_types:
            # em andamento (auto-referência por ponteiro) conta como ok
            return emitted_types[key] is not FAILED
        emitted_types[key] = IN_PROGRESS
        try:
            text, deps = render_type_def(d, fi)
        except Unsupported:
            emitted_types[key] = FAILED
            return False
        for k2, o2 in deps:
            if not add_type(fi, k2, o2, stack + (key,)):
                return False
        emitted_types[key] = (text, d)
        return True

    final = {}
    for name in sorted(chosen):
        s = chosen[name]
        fi = s["fi"]
        ok = True
        for kind, orig in s["used"]:
            if not add_type(fi, kind, orig):
                ok = False
                break
        if not ok:
            # tipo local que não dá para emitir: omite a declaração inteira
            stats["omitidas_tipo"] += 1
            continue
        final[name] = s
        stats["trocas_void"] += s["swapped"]
    return files, final, emitted_types, fis, stats, conflicts, set(externs)


def render_header(final, emitted_types, fis, declared, ram_dir, asm_dir) -> tuple[str, dict, dict]:
    lines = [
        "/* Gerado por decomp/tools/known_prototypes.py. NAO EDITE A MAO.",
        " * Assinaturas das funcoes ja casadas em decomp/src e tipos dos dados, para o m2c (--context).",
        " * Nao entra no build: nenhum .c inclui este arquivo. */",
    ]
    for n, t in BASE_TYPEDEFS:
        lines.append(f"typedef {t} {n};")
    lines.append("")
    # tipos: ordem por (arquivo, ordem no fonte)
    n_types = 0
    structs = {}   # nome emitido -> texto, para as sugestoes de struct Actor
    by_file = {}
    for (stem, kind, orig), v in emitted_types.items():
        if not isinstance(v, tuple):
            continue
        # só tipos realmente usados (alcançáveis) já estão aqui: add_type só roda p/ usados,
        # mas tipos de decls omitidas podem sobrar; filtramos abaixo.
        by_file.setdefault(stem, []).append((kind, orig, v))
    used_final = set()
    for s in final.values():
        stack = list(s["used"])
        while stack:
            kind, orig = stack.pop()
            key = (s["fi"].stem, kind, orig)
            if key in used_final or key not in emitted_types or not isinstance(emitted_types[key], tuple):
                continue
            used_final.add(key)
            _, d = emitted_types[key]
            try:
                _, deps = render_type_def(d, s["fi"])
            except Unsupported:
                continue
            stack.extend(deps)
    for stem in sorted(by_file):
        fi = fis[stem]
        pos = {id(d): n for n, d in enumerate(fi.lt.order)}
        for kind, orig, (text, d) in sorted(by_file[stem], key=lambda x: pos[id(x[2][1])]):
            if (stem, kind, orig) in used_final:
                lines.append(text)
                n_types += 1
                if text.startswith("struct "):
                    structs[text.split()[1]] = text
                elif text.startswith("typedef struct {"):
                    structs[text.rstrip(";").split()[-1]] = text
    lines.append("")
    funcs = [s for s in final.values() if s["kind"] == "func"]
    data = [s for s in final.values() if s["kind"] == "data"]
    ctx = data_context.build({s["name"]: s["text"] for s in data},
                             {n for n in declared if n.startswith("D_")}, structs, ram_dir, asm_dir)
    lines.extend(ctx["types"])
    externs = dict(ctx["externs"])
    for s in data:
        note = ctx["c_comments"].get(s["name"])
        externs[s["name"]] = "extern " + s["text"] + ";" + (f" {note}" if note else "")
    lines.extend(externs[n] for n in sorted(externs))
    lines.append("")
    for s in sorted(funcs, key=lambda s: s["name"]):
        lines.append(s["text"] + ";")
    counts = {"funcoes": len(funcs), "dados": len(data), "structs": n_types, **ctx["counts"]}
    return "\n".join(lines) + "\n", counts, ctx["report"]


def run_full(src: Path, ram_dir: Path | None = None, asm_dir: Path | None = None):
    files, final, emitted, fis, stats, conflicts, declared = generate(src)
    text, counts, report = render_header(final, emitted, fis, declared, ram_dir, asm_dir)
    return text, counts, stats, conflicts, len(files), report


def run(src: Path, ram_dir: Path | None = None, asm_dir: Path | None = None):
    return run_full(src, ram_dir, asm_dir)[:5]


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--src", type=Path, default=DEFAULT_SRC)
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT)
    ap.add_argument("--check", action="store_true", help="falha se o arquivo estiver desatualizado")
    ap.add_argument("--ram-dir", type=Path, default=DEFAULT_RAM)
    ap.add_argument("--asm-dir", type=Path, default=DEFAULT_ASM)
    ap.add_argument("--report", type=Path, help="grava o relatorio dos dados neste arquivo")
    a = ap.parse_args(argv)
    text, counts, stats, conflicts, nfiles, report = run_full(a.src, a.ram_dir, a.asm_dir)
    print(f"arquivos casados lidos: {nfiles}")
    print(f"funcoes emitidas: {counts['funcoes']} | dados (extern): {counts['dados']}")
    print(f"structs/typedefs incluidos: {counts['structs']}")
    print(f"dados so do mapa de RAM: {counts['mapa']} | deduzidos (alta): {counts['deduzidos']}")
    print(f"conflitos .c x mapa: {len(report['conflitos'])} | enderecos fora de simbolo D_: "
          f"{len(report['fora_de_simbolo'])} | sugestoes de Actor: {len(report['sugestoes_actor'])}")
    print(f"trocas por void *: {stats['trocas_void']}")
    if a.report:
        a.report.parent.mkdir(parents=True, exist_ok=True)
        a.report.write_text(data_context.format_report(report), encoding="utf-8")
    print(f"conflitos entre extern (nada emitido): {len(conflicts)}")
    for k in ("omitidas_definicao", "omitidas_extern", "omitidas_tipo", "extern_sem_info", "def_duplicada"):
        if stats[k]:
            print(f"{k}: {stats[k]}")
    data = text.encode("utf-8")
    if a.check:
        cur = a.out.read_bytes() if a.out.is_file() else None
        if cur != data:
            print(f"DESATUALIZADO: {a.out}. Rode: python decomp/tools/known_prototypes.py", file=sys.stderr)
            return 1
        print("known_functions.h em dia.")
        return 0
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_bytes(data)
    print(f"gravado: {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
