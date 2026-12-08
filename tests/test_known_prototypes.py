"""Cabeçalho de assinaturas das funções casadas (decomp/tools/known_prototypes.py)."""
from __future__ import annotations

import re
import tempfile
import unittest
from pathlib import Path

from decomp.tools import known_prototypes as kp

try:
    from pycparser import CParser, c_ast
except ImportError:  # pragma: no cover
    CParser = None


def make_src(files: dict[str, str], matched: list[str]) -> Path:
    """Cria um decomp/src sintético. `matched` lista os arquivos que entram em functions.tsv."""
    root = Path(tempfile.mkdtemp())
    for name, text in files.items():
        (root / name).write_text(text, encoding="utf-8")
    rows = [f"{Path(f).stem}\t0x0\t0x4\t{f}" for f in matched]
    (root / "functions.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8")
    return root


def header(files: dict[str, str], matched: list[str] | None = None):
    src = make_src(files, list(files) if matched is None else matched)
    text, counts, stats, conflicts, _ = kp.run(src)
    return text, counts, stats, conflicts


class KnownPrototypesTest(unittest.TestCase):
    def test_simple_definition(self):
        text, counts, _, _ = header({"FUN_00100000.c": "int FUN_00100000(int a, char *s) { return a; }\n"})
        self.assertIn("int FUN_00100000(int a0, char *a1);", text)
        self.assertEqual(counts["funcoes"], 1)
        self.assertIn("typedef int s32;", text)

    def test_unmatched_function_is_left_out(self):
        files = {
            "FUN_00100000.c": "void FUN_00100000(void) { }\n",
            "FUN_00100010.c": "void FUN_00100010(int x) { }\n",
        }
        text, _, _, _ = header(files, matched=["FUN_00100000.c"])
        self.assertIn("FUN_00100000(void)", text)
        self.assertNotIn("FUN_00100010", text)

    def test_local_struct_and_typedef_are_renamed_per_file(self):
        a = "typedef struct H { char p[0xC]; int w; } H;\nvoid FUN_00100000(H **p, char *s) { }\n"
        b = "typedef struct H { int other; } H;\nvoid FUN_00100010(H *p) { }\n"
        text, counts, _, _ = header({"FUN_00100000.c": a, "FUN_00100010.c": b})
        self.assertIn("struct H__FUN_00100000 { char p[12]; int w; };", text)
        self.assertIn("typedef struct H__FUN_00100000 H__FUN_00100000;", text)
        self.assertIn("void FUN_00100000(H__FUN_00100000 **a0, char *a1);", text)
        self.assertIn("void FUN_00100010(H__FUN_00100010 *a0);", text)
        self.assertNotRegex(text, r"\bH\b")
        self.assertEqual(counts["structs"], 4)

    def test_unusable_struct_pointer_becomes_void_pointer(self):
        src = ("struct Bad { int x : 3; };\n"
               "void FUN_00100000(struct Bad *p, unknown_t *q) { }\n")
        text, _, stats, _ = header({"FUN_00100000.c": src})
        self.assertIn("void FUN_00100000(void *a0, void *a1);", text)
        self.assertNotIn("Bad", text)
        self.assertEqual(stats["trocas_void"], 2)

    def test_by_value_undefined_type_is_omitted(self):
        text, counts, _, _ = header({"FUN_00100000.c": "void FUN_00100000(unknown_t v) { }\n"})
        self.assertEqual(counts["funcoes"], 0)
        self.assertNotIn("unknown_t", text)

    def test_extern_conflict_emits_nothing(self):
        files = {
            "FUN_00100000.c": "extern int FUN_00200000(int a);\nvoid FUN_00100000(void) { FUN_00200000(1); }\n",
            "FUN_00100010.c": "extern void FUN_00200000(char *a);\nvoid FUN_00100010(void) { }\n",
        }
        text, _, _, conflicts = header(files)
        self.assertEqual(conflicts, ["FUN_00200000"])
        self.assertNotIn("FUN_00200000", text)

    def test_agreeing_externs_are_emitted_once_and_definition_wins(self):
        files = {
            "FUN_00100000.c": "extern int FUN_00200000(int a);\nextern char D_00300000[];\n"
                              "extern void FUN_00100010(char *p);\nvoid FUN_00100000(void) { }\n",
            "FUN_00100010.c": "extern int FUN_00200000(int b);\nextern char D_00300000[];\n"
                              "void FUN_00100010(int *p) { }\n",
        }
        text, counts, _, conflicts = header(files)
        self.assertEqual(conflicts, [])
        self.assertEqual(text.count("FUN_00200000("), 1)
        self.assertEqual(text.count("D_00300000"), 1)
        self.assertIn("void FUN_00100010(int *a0);", text)
        self.assertNotIn("char *a0", text)

    def test_empty_extern_params_carry_no_information(self):
        files = {"FUN_00100000.c": "extern int FUN_00200000();\nvoid FUN_00100000(void) { }\n"}
        text, _, stats, _ = header(files)
        self.assertNotIn("FUN_00200000", text)
        self.assertEqual(stats["extern_sem_info"], 1)

    def test_no_macros_attributes_or_includes(self):
        src = ('#include "../include/common.h"\n#define X 1\n'
               "void FUN_00100000(u32 a, f32 b) { }\n")
        text, _, _, _ = header({"FUN_00100000.c": src})
        self.assertNotRegex(text, r"(?m)^\s*#")
        self.assertNotIn("__attribute__", text)
        self.assertIn("void FUN_00100000(u32 a0, f32 a1);", text)

    def test_check_detects_stale_header(self):
        src = make_src({"FUN_00100000.c": "void FUN_00100000(void) { }\n"}, ["FUN_00100000.c"])
        out = Path(tempfile.mkdtemp()) / "known_functions.h"
        self.assertEqual(kp.main(["--src", str(src), "--out", str(out), "--check"]), 1)
        self.assertEqual(kp.main(["--src", str(src), "--out", str(out)]), 0)
        self.assertEqual(kp.main(["--src", str(src), "--out", str(out), "--check"]), 0)
        (src / "FUN_00100000.c").write_text("int FUN_00100000(void) { return 0; }\n", encoding="utf-8")
        self.assertEqual(kp.main(["--src", str(src), "--out", str(out), "--check"]), 1)

    @unittest.skipIf(CParser is None, "pycparser indisponível")
    def test_header_is_parseable_and_names_are_unique(self):
        files = {
            "FUN_00100000.c": "typedef struct H { char p[0xC]; int w; } H;\n"
                              "extern void FUN_00174b78(H **p);\nextern char D_006C7400[];\n"
                              "extern void FUN_00182700(void (*)(void));\n"
                              "void FUN_00100000(H **p, char *s) { }\n",
            "FUN_00100010.c": "struct Obj { int a[0x10 - 4]; };\n"
                              "typedef struct { short x; } Anon;\n"
                              "float FUN_00100010(short a, struct Obj *o, Anon *z) { return 1.0f; }\n",
        }
        text, _, _, _ = header(files)
        ast = CParser().parse(re.sub(r"/\*.*?\*/", "", text, flags=re.S))
        names = [n.name for n in ast.ext if isinstance(n, (c_ast.Decl, c_ast.Typedef)) and n.name]
        self.assertEqual(len(names), len(set(names)))
        self.assertIn("FUN_00100010", names)


if __name__ == "__main__":
    unittest.main()
