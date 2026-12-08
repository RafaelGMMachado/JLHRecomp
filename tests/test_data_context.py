"""Tipos dos dados no cabeçalho do m2c: import_ram_map, data_context e infer_data_types.

Tudo com dados sintéticos. Com a variável M2C_DIR (pasta do m2c) os testes também usam o
pycparser que vem com ele e rodam o próprio m2c; sem pycparser algum, são pulados.
"""
from __future__ import annotations

import json
import os
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from decomp.tools import import_ram_map as imp
from decomp.tools import known_prototypes as kp

import infer_data_types as inf  # noqa: E402  (known_prototypes põe decomp/tools no sys.path)
import data_context as dc  # noqa: E402

REPO = Path(__file__).resolve().parents[1]
M2C_DIR = os.environ.get("M2C_DIR")

try:
    from pycparser import CParser
except ImportError:
    CParser = None
    if M2C_DIR:
        sys.path.append(M2C_DIR)
        from m2c_pycparser.c_parser import CParser  # type: ignore

DATA_S = """\
dlabel D_00300000
    /* 0 00300000 */ .asciz "hello world"
enddlabel D_00300000
dlabel D_00300010
    /* 0 00300010 */ .word FUN_00100000
    /* 0 00300014 */ .word func_00100010
    /* 0 00300018 */ .word 0x00000000
enddlabel D_00300010
dlabel D_00300020
    /* 0 00300020 */ .float 1.5
enddlabel D_00300020
dlabel D_00300024
    /* 0 00300024 */ .word 0x7FC00000
enddlabel D_00300024
dlabel D_00300028
    /* 0 00300028 */ .word D_00300000
    /* 0 0030002C */ .word D_00300020
enddlabel D_00300028
dlabel D_00300030
    /* 0 00300030 */ .short 1
    /* 0 00300032 */ .short -2
    /* 0 00300034 */ .short 3
    /* 0 00300036 */ .short 4
enddlabel D_00300030
dlabel D_00300038
    /* 00300038 */ .space 0x40
enddlabel D_00300038
dlabel D_00300078
    /* 00300078 */ .space 0x04
enddlabel D_00300078
dlabel D_0030007C
    /* 0030007C */ .space 0x04
enddlabel D_0030007C
dlabel D_0030007F
    /* 0030007F */ .space 0x11
enddlabel D_0030007F
"""
TEXT_S = "glabel FUN_00100000\nglabel func_00100010\n"
RAM = [
    ("0x0030003A", "u16", "mid_field", "campo no meio", "confirmado", "mapa.txt"),
    ("0x00300040", "Actor *", "hero", "ponteiro */ do heroi", "hipotese", "mapa.txt"),
    ("0x00300078", "u32", "clashing", "conflita com o .c", "confirmado", "mapa.txt"),
    ("0x0030007C", "u32", "counter", "contador", "confirmado", "mapa.txt"),
    ("0x00300080", "f32", "odd_start", "simbolo em endereco impar", "confirmado", "mapa.txt"),
    ("0x01000000", "u8", "heap_value", "fora do ELF", "confirmado", "mapa.txt"),
]
ACTOR = [("0x000", "u32", "class_ptr", "c"), ("0x02C", "char *", "type_name", "n"),
         ("0x444", "f32", "health", "h"), ("0x7A4", "u8", "holding", "o")]


def write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def fixture() -> tuple[Path, Path, Path]:
    root = Path(tempfile.mkdtemp())
    src, ram, asm = root / "src", root / "ram", root / "asm"
    write(src / "FUN_00100000.c",
          "typedef struct { char pad[0x444]; float hp; } Foe;\n"
          "extern float D_00300078;\nvoid FUN_00100000(Foe *f) { }\n")
    write(src / "functions.tsv", "FUN_00100000\t0x0\t0x4\tFUN_00100000.c\n")
    write(ram / "ram_map.tsv", "\n".join("\t".join(r) for r in [tuple(imp.RAM_HEADER), *RAM]) + "\n")
    write(ram / "actor_layout.tsv", "\n".join("\t".join(r) for r in [tuple(imp.ACTOR_HEADER), *ACTOR]) + "\n")
    write(asm / "data" / "cod" / "a.data.s", DATA_S)
    write(asm / "cod" / "000000.s", TEXT_S)
    return src, ram, asm


def build_header():
    text, counts, _, _, _, report = kp.run_full(*fixture())
    return text, counts, report


class ImportTest(unittest.TestCase):
    def source(self) -> Path:
        d = Path(tempfile.mkdtemp())
        write(d / "mapa.txt",
              "# comentario\n"
              "0x003FAD8C  u32  Inventario - contador\n"
              "0x01E263A2  u16  Vida - copia? (tipo?)\n"
              "0x003A5454  u32  ? Segunda palavra\n"
              "0x006C2D6C  f32  Jogador Esq - Vida\n")
        write(d / "notas_codigo.txt",
              "0x3fad8c\n[32-bit] Inventory: number of entries\n\n"
              "0x3a5451\n[8-bit] Story flags\nbit0 = started\n\n"
              "0x3a5ce0\n[120 bytes] Hero data\n")
        write(d / "mapa.csv", "ENDERECO;ROTULO;DESCRICAO\n3FAD8C;Inventario;[32-bit] x\n")
        write(d / "projeto.json", json.dumps(
            {"autor": "alguem", "deslocamentos": {"0x00C": "no do HUD -> ator", "0x444": "ator: vida (float)"}}))
        return d

    def test_types_confidence_and_notes(self):
        rows = {r[0]: r for r in imp.build_ram_rows(self.source())}
        self.assertEqual(rows["0x01E263A2"][4], "hipotese")     # (tipo?)
        self.assertNotIn("tipo?", rows["0x01E263A2"][3])
        self.assertEqual(rows["0x003A5454"][4], "hipotese")     # prefixo '?'
        self.assertEqual(rows["0x003FAD8C"][1:3], ["u32", "inventory_number_of_entries"])
        self.assertEqual(rows["0x003FAD8C"][4:], ["confirmado", "mapa.txt+notas_codigo.txt"])
        self.assertEqual(rows["0x003A5451"][1], "u8")
        self.assertIn("bit0 = started", rows["0x003A5451"][3])
        self.assertEqual(rows["0x006C2D6C"][2], "left_player_health")
        self.assertNotIn("0x003A5CE0", rows)                    # bloco, sem tipo escalar

    def test_actor_layout_skips_offsets_of_other_objects(self):
        self.assertEqual([r[:3] for r in imp.build_actor_rows(self.source())], [["0x444", "f32", "health"]])

    def test_writes_and_checks(self):
        src, out = self.source(), Path(tempfile.mkdtemp())
        args = ["--source", str(src), "--out-dir", str(out)]
        self.assertEqual(imp.main([*args, "--check"]), 1)
        self.assertEqual(imp.main(args), 0)
        self.assertEqual(imp.main([*args, "--check"]), 0)
        self.assertNotIn("alguem", (out / "actor_layout.tsv").read_text(encoding="utf-8"))

    def test_versioned_tables_are_clean(self):
        for name, header in (("ram_map.tsv", imp.RAM_HEADER), ("actor_layout.tsv", imp.ACTOR_HEADER)):
            lines = (REPO / "docs" / "ram" / name).read_text(encoding="utf-8").splitlines()
            self.assertEqual(lines[0].split("\t"), header)
            for ln in lines[1:]:
                self.assertEqual(len(ln.split("\t")), len(header), ln)
                self.assertNotRegex(ln, r"[A-Za-z]:[\\/]|@|/home/|Users")


class InferTest(unittest.TestCase):
    def setUp(self):
        self.symbols = {s["name"]: s for s in inf.parse_data_text(DATA_S)}
        self.functions = {"FUN_00100000", "func_00100010"}

    def infer(self, name):
        return inf.infer(self.symbols[name]["items"], self.functions)

    def test_string(self):
        self.assertEqual(self.infer("D_00300000"), {"kind": "string", "confidence": "alta", "decl": "char {n}[]"})

    def test_function_pointer_table(self):
        r = self.infer("D_00300010")
        self.assertEqual((r["kind"], r["confidence"], r["decl"]), ("function_table", "alta", "void (*{n}[3])()"))

    def test_float_and_nan(self):
        self.assertEqual(self.infer("D_00300020")["decl"], "f32 {n}")
        self.assertIsNone(self.infer("D_00300024"))
        self.assertEqual(inf.infer([("word", "0x3DCCCCCD")], set())["confidence"], "media")

    def test_pointer_and_s16_tables(self):
        self.assertEqual(self.infer("D_00300028")["kind"], "data_pointer_table")
        self.assertEqual(self.infer("D_00300030")["decl"], "s16 {n}[4]")

    def test_non_printable_string_and_bss_are_ignored(self):
        self.assertIsNone(inf.infer([("ascii", '"h"'), ("ascii", '"\\x8C"'), ("asciz", '"<"')], set()))
        self.assertIsNone(self.infer("D_00300038"))

    def test_extent_goes_to_next_label(self):
        self.assertEqual(self.symbols["D_00300038"]["end"], 0x00300078)
        self.assertEqual(self.symbols["D_0030007F"]["end"], 0x00300090)


class HeaderTest(unittest.TestCase):
    def test_c_extern_wins_over_map_and_is_reported(self):
        text, _, report = build_header()
        self.assertIn("extern float D_00300078; /* clashing: conflita com o .c */", text)
        self.assertEqual(text.count("D_00300078"), 1)
        self.assertEqual(len(report["conflitos"]), 1)
        self.assertIn("D_00300078", report["conflitos"][0])

    def test_field_in_the_middle_of_a_symbol(self):
        text, _, _ = build_header()
        body = re.search(r"struct Ram_D_00300038 \{(.*?)\};", text, re.S).group(1)
        body = [ln.split("; /*")[0].strip().rstrip(";") for ln in body.strip().splitlines()]
        self.assertEqual(body, ["char pad0[0x2]", "u16 f2", "char pad4[0x4]", "struct Actor *f8", "char padC[0x34]"])
        self.assertIn("extern struct Ram_D_00300038 D_00300038;", text)
        self.assertIn("extern u32 D_0030007C; /* counter: contador */", text)

    def test_odd_symbol_start_is_packed(self):
        text, _, _ = build_header()
        self.assertRegex(text, r"#pragma pack\(1\)\nstruct Ram_D_0030007F \{\n    char pad0\[0x1\];\n    f32 f1;")
        self.assertEqual(text.count("#pragma pack()"), 1)

    def test_actor_padding(self):
        text, _, _ = build_header()
        actor = re.search(r"struct Actor \{(.*?)\n\};", text, re.S).group(1)
        for line in ("u32 class_ptr;", "char pad_004[0x28];", "char *type_name;", "char pad_030[0x414];",
                     "f32 health;", "char pad_448[0x35C];", "u8 holding;", "char pad_7A5[0x3];"):
            self.assertIn(line, actor)
        fields, size, _ = dc.struct_layout("struct A {" + re.sub(r"/\*.*?\*/", "", actor) + "};", {})
        offsets = {f[3]: f[0] for f in fields}
        self.assertEqual((offsets["health"], offsets["holding"], size), (0x444, 0x7A4, 0x7A8))

    def test_overlapping_actor_fields_are_rejected(self):
        row = {"deslocamento": "0x2", "tipo": "u32", "nome": "x", "descricao": ""}
        with self.assertRaises(ValueError):
            dc.actor_fields([row])

    def test_local_struct_is_suggested_not_replaced(self):
        text, _, report = build_header()
        self.assertEqual(len(report["sugestoes_actor"]), 1)
        self.assertIn("health", report["sugestoes_actor"][0])
        self.assertRegex(text, r"void FUN_00100000\(Foe__FUN_00100000 \*a0\);")

    def test_deductions_only_high_confidence_and_outside_map(self):
        text, counts, report = build_header()
        self.assertIn("extern char D_00300000[]; /* deduzido */", text)
        self.assertIn("extern void (*D_00300010[3])(); /* deduzido */", text)
        self.assertIn("extern f32 D_00300020; /* deduzido */", text)
        self.assertEqual(counts["deduzidos"], 5)
        self.assertEqual(report["fora_de_simbolo"], ["0x01000000 heap_value"])

    @unittest.skipIf(CParser is None, "pycparser indisponível (defina M2C_DIR)")
    def test_header_is_parseable(self):
        for text in (build_header()[0], (REPO / "decomp/include/known_functions.h").read_text(encoding="utf-8")):
            CParser().parse(re.sub(r"/\*.*?\*/", "", text, flags=re.S))

    @unittest.skipUnless(M2C_DIR, "defina M2C_DIR para rodar o m2c")
    def test_m2c_accepts_versioned_header(self):
        asm = Path(tempfile.mkdtemp()) / "f.s"
        write(asm, "glabel FUN_00100000\n    lui $v0, %hi(D_006C2DCC)\n    jr $ra\n"
                   "    lw $v0, %lo(D_006C2DCC)($v0)\n")
        r = subprocess.run([sys.executable, str(Path(M2C_DIR) / "m2c.py"), "--target", "mips-gcc-c", "--no-cache",
                            "--context", str(REPO / "decomp/include/known_functions.h"), str(asm)],
                           capture_output=True, text=True, timeout=300)
        self.assertEqual(r.returncode, 0, r.stderr[-2000:])
        self.assertIn("D_006C2DCC.f0", r.stdout)


if __name__ == "__main__":
    unittest.main()
