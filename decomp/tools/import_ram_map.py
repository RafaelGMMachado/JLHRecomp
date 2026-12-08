#!/usr/bin/env python3
"""Importa o mapa de RAM (RetroAchievements) para docs/ram/ram_map.tsv e actor_layout.tsv.

Origem (somente leitura): uma pasta com mapa.txt, mapa.csv, notas_codigo.txt e projeto.json
(só a chave `deslocamentos` do JSON é lida). Por padrão local-data/ra-map deste repositório ou,
numa worktree, o do repositório principal (variável ORQ_MAIN_REPO).

O endereço do mapa é o endereço virtual do EE, o mesmo de D_<endereço> do splat. Nomes, tipos
e descrições são referência externa: `confirmado` quer dizer "sem ressalva na origem".

Uso: python decomp/tools/import_ram_map.py [--source PASTA] [--out-dir docs/ram] [--check]
Só biblioteca padrão do Python.
"""
from __future__ import annotations

import argparse
import csv
import json
import os
import re
import sys
import unicodedata
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DEFAULT_OUT = REPO / "docs" / "ram"
RAM_HEADER = ["endereco", "tipo", "nome", "descricao", "confianca", "fonte"]
ACTOR_HEADER = ["deslocamento", "tipo", "nome", "descricao"]
MAX_DESC = 400

# Pointers that the notes describe as pointing to an actor object.
ACTOR_POINTERS = {0x006C2DCC, 0x006C2E84}

# Actor fields: the source only has offset and description; types and names are curated here.
ACTOR_FIELDS = {
    0x000: ("u32", "class_ptr", "class (vtable-like address; one value identifies enemies)"),
    0x02C: ("char *", "type_name", "pointer to the type name string (Ai_...)"),
    0x050: ("u32", "flags", "flags (alive and dead patterns differ)"),
    0x180: ("void *", "ai_script", "pointer to the AI script"),
    0x444: ("f32", "health", "health"),
    0x480: ("f32", "time_scale", "Time Shift scale (1.0 normal, 0.16 affected)"),
    0x7A4: ("u8", "holding_object", "hero actor: holding a scenery object (1/0); width is a hypothesis"),
}

# Portuguese fallbacks for addresses without an English code note.
PT_FIELDS = [
    (r"bloqueado \(1\)", "locked"), (r"skins \(", "skins"), (r"ultima skin", "newest_skin"),
    (r"nivel$", "level"), (r"pontos de poder", "power_points"), (r"xp no nivel atual", "xp_current"),
    (r"xp p/ proximo", "xp_to_next_level"), (r"xp total", "xp_total"),
]
PT_PLAYER = [
    (r"vida maxima", "max_health"), (r"vida exibida", "shown_health"), (r"vida$", "health"),
    (r"energia maxima", "max_energy"), (r"energia$", "energy"), (r"barra de super", "super_meter"),
    (r"nivel real", "hero_level"), (r"ponteiro de ia", "ai_pointer"),
]
PT_NAMES = {
    0x003FAF78: "stage_counter_unknown", 0x003FAC4C: "pause_menu_open", 0x003F786C: "in_menu",
    0x003F7604: "difficulty", 0x0066794C: "difficulty_checkpoint_copy", 0x003FAD8C: "inventory_count",
    0x003FA19C: "game_completed_candidate_a", 0x003FAB48: "game_completed_candidate_b",
    0x003FB004: "game_completed_candidate_c", 0x003A5461: "last_stage_completed_text",
    0x00667B7C: "hero_table_snapshot", 0x006973FC: "continuous_effect_active",
    0x006973E0: "effect_intensity", 0x003FACB8: "left_hero_down", 0x003FACBC: "right_hero_down",
    0x003FAC30: "left_hero_down_timer", 0x003FAC32: "right_hero_down_timer",
    0x003F731C: "not_two_player_flag_a", 0x003FB114: "not_two_player_flag_b",
    0x003FB1C9: "controlling_left_hero", 0x003FB1C8: "controlling_right_hero",
    0x006C34A0: "left_hero_ai_mode", 0x006C349C: "left_hero_ai_range",
    0x006C369C: "right_hero_ai_mode", 0x006C3698: "right_hero_ai_range",
    0x014F40BC: "e3l5_panels_remaining", 0x003FBB98: "boss_health_bar_node",
    0x01DF3EE2: "discarded_not_health", 0x01E263A2: "health_copy_candidate",
    0x005ADD4B: "stage_level_char", 0x004C0120: "active_cheats", 0x003F6E40: "debug_infinite_energy", 0x003F6E44: "debug_invincibility",
}


# The map types these as a whole word, while the code note names only part of it.
NAME_OVERRIDES = {
    0x003A5450: "story_progress_word_1", 0x003A5458: "story_progress_word_3",
    0x003A5471: "story_section", 0x003A5472: "story_section_number",
}


def ascii_text(s: str) -> str:
    s = unicodedata.normalize("NFKD", s).encode("ascii", "ignore").decode("ascii")
    return re.sub(r"\s+", " ", s).strip()


def snake(s: str) -> str:
    return re.sub(r"[^a-z0-9]+", "_", ascii_text(s).lower()).strip("_")


def read(path: Path) -> str:
    return path.read_text(encoding="utf-8-sig", errors="replace")


def parse_map_txt(text: str) -> dict[int, dict]:
    """`0xADDR  TYPE  DESC`; the first entry without '?' wins for a repeated address."""
    out: dict[int, dict] = {}
    for ln in text.splitlines():
        m = re.match(r"0x([0-9A-Fa-f]+)\s+([us](?:8|16|32)|f32)\s+(.*)", ln)
        if not m:
            continue
        addr, typ, desc = int(m.group(1), 16), m.group(2), m.group(3).strip()
        hyp = desc.startswith("?") or "(tipo?)" in desc or desc.startswith("NAO e") or "presumido" in desc
        e = {"type": typ, "desc": desc.lstrip("? ").replace("(tipo?)", "").strip(" ;,"), "hyp": hyp}
        if addr not in out or (out[addr]["hyp"] and not hyp):
            out[addr] = e
    return out


def parse_notes(text: str) -> dict[int, dict]:
    """Blocos `0xaddr` seguidos de `[N-bit ...] descrição` e linhas de valores."""
    out: dict[int, dict] = {}
    parts = re.split(r"(?m)^0x([0-9A-Fa-f]+)[ \t]*$", text)
    for addr, body in zip(parts[1::2], parts[2::2]):
        lines = [ln.strip() for ln in body.splitlines() if ln.strip()]
        if not lines:
            continue
        m = re.match(r"\[([^\]]*)\]\s*(.*)", lines[0])
        tag, first = (m.group(1), m.group(2)) if m else ("", lines[0])
        w = re.match(r"(8|16|32)-bit(.*)", tag)
        typ = None
        if w:
            typ = "f32" if "float" in w.group(2) else f"u{w.group(1)}"
        out[int(addr, 16)] = {"type": typ, "first": first, "extra": lines[1:]}
    return out


def parse_csv(text: str) -> dict[int, dict]:
    out: dict[int, dict] = {}
    for row in list(csv.reader(text.splitlines(), delimiter=";"))[1:]:
        if len(row) < 3 or not re.fullmatch(r"[0-9A-Fa-f]+", row[0].strip()):
            continue
        w = re.match(r"\[(8|16|32)-bit\]\s*(.*)", row[2])
        if w:
            out.setdefault(int(row[0], 16), {"type": f"u{w.group(1)}", "label": row[1], "desc": w.group(2)})
    return out


def english_name(first: str) -> str:
    s = re.sub(r"\(\d+\) shields", "", first)
    s = re.sub(r"entry ([0-9]+)/[0-9]+", lambda m: "item " + m.group(1), s)
    s = re.sub(r"\((?:\d|\+|max|the |first|class|written|e\.g|')[^)]*\)", "", s)
    s = re.split(r";| - |\. |=| at 0x| of \(|, e\.g", s)[0]
    return "_".join(snake(s).split("_")[:9]).strip("_")


def portuguese_name(addr: int, desc: str) -> str:
    if addr in PT_NAMES:
        return PT_NAMES[addr]
    d = ascii_text(desc).lower()
    m = re.match(r"inventario - item (\d+) - (codigo|quantidade)", d)
    if m:
        return f"inventory_item_{m.group(1)}_{'code' if m.group(2) == 'codigo' else 'quantity'}"
    m = re.match(r"jogador (esq|dir) - (.*)", d)
    if m:
        side = "left" if m.group(1) == "esq" else "right"
        rest = re.split(r" \(", m.group(2))[0].strip()
        if rest.startswith("heroi em campo"):
            return f"{side}_player_hero_index"
        for pat, name in PT_PLAYER:
            if re.match(pat, rest):
                return f"{side}_player_{name}"
    if d.startswith("loja - comprado:"):
        return "shop_bought_" + snake(re.split(r" \(\d", d.split(":", 1)[1])[0])
    if " - " in d:
        who, what = d.split(" - ", 1)
        who = snake(who.replace("heroi", "hero"))
        m = re.match(r"rank (.*?)(?: \(.*)?$", what)
        if m:
            return f"{who}_rank_{snake(m.group(1))}"
        for pat, name in PT_FIELDS:
            if re.match(pat, what):
                return f"{who}_{name}"
    return f"ram_{addr:08x}"


def build_ram_rows(source: Path) -> list[list[str]]:
    txt = parse_map_txt(read(source / "mapa.txt"))
    notes = parse_notes(read(source / "notas_codigo.txt"))
    table = parse_csv(read(source / "mapa.csv")) if (source / "mapa.csv").is_file() else {}
    rows, seen = [], {}
    for addr in sorted(set(txt) | set(notes) | set(table)):
        t, n, c = txt.get(addr), notes.get(addr), table.get(addr)
        typ = t["type"] if t else (n["type"] if n and n["type"] else (c["type"] if c else None))
        if typ is None or addr >= 0x02000000:
            continue  # block notes ("[120 bytes]") have no scalar type
        desc, sources = [], []
        if t:
            desc.append(t["desc"])
            sources.append("mapa.txt")
        if n:
            desc.append("; ".join([n["first"], *n["extra"]]))
            sources.append("notas_codigo.txt")
        if not t and not n:
            desc.append(f"{c['label']} - {c['desc']}".strip(" -"))
            sources.append("mapa.csv")
        # a block note ("[132 bytes]") names the block, not the scalar at its first address
        name = NAME_OVERRIDES.get(addr) or (english_name(n["first"]) if n and (n["type"] or not t) else "")
        if not name:
            name = portuguese_name(addr, t["desc"] if t else c["label"])
        if name[0].isdigit():
            name = "ram_" + name
        if name in seen:
            name = f"{name}_{addr:08x}"
        seen[name] = addr
        if addr in ACTOR_POINTERS:
            typ = "Actor *"
        text = ascii_text(" | ".join(desc)).replace("*/", "* /")
        if len(text) > MAX_DESC:
            text = text[:MAX_DESC - 3].rstrip() + "..."
        conf = "hipotese" if (t and t["hyp"]) else "confirmado"
        rows.append([f"0x{addr:08X}", typ, name, text, conf, "+".join(sources)])
    return rows


def build_actor_rows(source: Path) -> list[list[str]]:
    offsets = json.loads(read(source / "projeto.json"))["deslocamentos"]
    rows = []
    for key, desc in sorted(offsets.items(), key=lambda kv: int(kv[0], 16)):
        off = int(key, 16)
        if not ascii_text(desc).lower().startswith("ator"):
            continue  # offset of another object (e.g. a HUD node), not of the actor
        typ, name, text = ACTOR_FIELDS.get(off, ("u32", f"field_{off:03x}", ascii_text(desc)))
        rows.append([f"0x{off:03X}", typ, name, text])
    return rows


def render_tsv(header: list[str], rows: list[list[str]]) -> bytes:
    return "".join("\t".join(r) + "\n" for r in [header, *rows]).encode("utf-8")


def default_source() -> Path:
    local = REPO / "local-data" / "ra-map"
    main_repo = os.environ.get("ORQ_MAIN_REPO")
    if not local.is_dir() and main_repo:
        return Path(main_repo) / "local-data" / "ra-map"
    return local


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--source", type=Path, default=default_source())
    ap.add_argument("--out-dir", type=Path, default=DEFAULT_OUT)
    ap.add_argument("--check", action="store_true", help="falha se os TSV estiverem desatualizados")
    a = ap.parse_args(argv)
    ram, actor = build_ram_rows(a.source), build_actor_rows(a.source)
    outputs = {"ram_map.tsv": render_tsv(RAM_HEADER, ram), "actor_layout.tsv": render_tsv(ACTOR_HEADER, actor)}
    stale = []
    for name, data in outputs.items():
        path = a.out_dir / name
        if a.check:
            if not path.is_file() or path.read_bytes().replace(b"\r\n", b"\n") != data:
                stale.append(name)
        else:
            a.out_dir.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
    hyp = sum(r[4] == "hipotese" for r in ram)
    unnamed = sum(r[2].startswith("ram_") for r in ram)
    print(f"enderecos: {len(ram)} (hipotese: {hyp}; sem nome: {unnamed}) | campos do ator: {len(actor)}")
    if stale:
        print(f"DESATUALIZADO: {', '.join(stale)}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
