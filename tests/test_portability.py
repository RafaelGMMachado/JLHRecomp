from __future__ import annotations

import contextlib
import io
import re
import shutil
import tempfile
import unittest
from pathlib import Path

from decomp.tools import check_portability as gate
from decomp.tools import permute

ROOT = Path(__file__).resolve().parents[1]
ZIG = shutil.which("zig")
COMPILERS = permute.DEFAULTS["compilers"]
HAS_EE = (COMPILERS / "ee-gcc2.95.3-136/bin/ee-gcc.exe").is_file()
COMMON = '#include "../include/common.h"\n'
CLEAN = COMMON + 'asm(".extern D_003FA880, 4");\nextern s32 D_003FA880;\ns64 f(s64 x) { return x + D_003FA880; }\n'
DIRTY = "long g(int x) { return *(int *)x; }\n"


class Tree:
    """Cópia mínima do layout decomp/{src,include} num diretório temporário."""

    def __init__(self, testcase: unittest.TestCase):
        temp = tempfile.TemporaryDirectory()
        testcase.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.src = self.root / "src"
        self.include = self.root / "include"
        self.structs = self.include / "structs"
        self.baseline = self.root / "baseline.tsv"
        self.src.mkdir()
        self.structs.mkdir(parents=True)
        shutil.copyfile(ROOT / "decomp/include/common.h", self.include / "common.h")

    def write(self, name: str, text: str) -> Path:
        path = self.src / name
        path.write_text(text, encoding="utf-8")
        return path

    def run(self, *extra: str) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            code = gate.main(["--src", str(self.src), "--structs", str(self.structs),
                              "--baseline", str(self.baseline), *extra])
        return code, out.getvalue()


class LintTests(unittest.TestCase):
    def test_long_ignores_comments_strings_and_long_long(self):
        found = gate.lint('/* long */ // long\nlong long a; char *s = "long"; unsigned long b; long c; int long_name;\n')
        self.assertEqual(found["lint:long"], 2)

    def test_literal_pointer(self):
        for code in ("*(s32 *)0x3F0000 = 1;", "p = (char *)(0x70000000);", "((void (*)(int))0x100000)(1);",
                     "q = (volatile unsigned int *) 4096;", "r = (struct Obj **)-1;"):
            self.assertEqual(gate.lint(code)["lint:literal-pointer"], 1, code)
        for code in ("p = (char *)0;", "p = (char *)0x0;", "n = sizeof(char *) * 4;", "p = (char *)q + 0x10;",
                     "x = (a * b) + 3;", "x = (float)3;"):
            self.assertEqual(gate.lint(code)["lint:literal-pointer"], 0, code)

    def test_header_diagnostic_counts_for_the_including_source(self):
        output = ("In file included from a.c:1:\n./x.h:2:3: error: bad [-Werror,-Wint-conversion]\n"
                  "b.c:1:1: error: 'n' declared as an array with a negative size\n")
        found = gate.parse_diagnostics(output, {"a.c", "b.c"})
        self.assertEqual(found, {"a.c": {"int-conversion": 1}, "b.c": {"static-assert": 1}})

    def test_unattributable_diagnostic_is_a_tool_error(self):
        with self.assertRaises(gate.ToolError):
            gate.parse_diagnostics("error: unknown argument: '-x'\n", {"a.c"})


@unittest.skipUnless(ZIG, "zig não está no PATH: checagem no host pulada")
class GateTests(unittest.TestCase):
    def test_clean_file_passes(self):
        tree = Tree(self)
        tree.write("clean.c", CLEAN)
        code, out = tree.run()
        self.assertEqual(code, 0, out)

    def test_new_file_with_long_and_raw_cast_fails(self):
        tree = Tree(self)
        tree.write("clean.c", CLEAN)
        tree.write("dirty.c", DIRTY)
        code, out = tree.run()
        self.assertEqual(code, 1, out)
        self.assertIn("dirty.c: lint:long 0 -> 1", out)
        self.assertIn("dirty.c: x86_64:int-to-pointer-cast 0 -> 1", out)
        self.assertNotIn("i386:int-to-pointer-cast", out)
        self.assertNotIn("clean.c", out)

    def test_ratchet(self):
        tree = Tree(self)
        tree.write("old.c", DIRTY)
        self.assertEqual(tree.run("--update-baseline")[0], 0)
        code, out = tree.run()
        self.assertEqual(code, 0, out)
        tree.write("old.c", DIRTY + "long h;\n")
        code, out = tree.run()
        self.assertEqual(code, 1, out)
        self.assertIn("old.c: lint:long 1 -> 2", out)
        tree.write("old.c", CLEAN)
        code, out = tree.run()
        self.assertEqual(code, 0, out)
        self.assertIn("AVISO: old.c melhorou em lint:long (1 -> 0)", out)

    def test_layout_assert_and_missing_include_do_not_hide_other_files(self):
        tree = Tree(self)
        tree.write("a.c", '#include "nao_existe.h"\n')
        tree.write("b.c", COMMON + "typedef struct { char *p; s32 x; } P;\nJLH_ASSERT_OFFSET(P, x, 4);\n")
        tree.write("c.c", "void f(void) { g(); }\n")
        code, out = tree.run()
        self.assertEqual(code, 1, out)
        self.assertIn("a.c: x86_64:compile-error", out)
        self.assertIn("b.c: x86_64:static-assert", out)  # ponteiro de 8 bytes muda o offset
        self.assertNotIn("b.c: i386", out)
        self.assertIn("c.c: i386:implicit-function-declaration", out)

    def test_broken_zig_is_not_a_pass(self):
        tree = Tree(self)
        tree.write("clean.c", CLEAN)
        code, out = tree.run("--zig", str(tree.root / "sem-zig.exe"))
        self.assertEqual(code, 2, out)

    def test_repository_passes(self):
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            code = gate.main([])
        self.assertEqual(code, 0, out.getvalue())


def convert(text: str) -> str:
    """Conversão para os tipos de common.h, só em memória (os .c do repositório não mudam)."""
    text = re.sub(r"(?m)^typedef (?:signed|unsigned|short|int|float|double)\b.*\n", "", text)
    text = re.sub(r"\bunsigned long\b", "u64", text)
    return COMMON + re.sub(r"\blong\b", "s64", text)


@unittest.skipUnless(HAS_EE, "ee-gcc 2.95.3-136 ausente: neutralidade do common.h não verificada")
class EeNeutralityTests(unittest.TestCase):
    # long em struct, unsigned long em global e bloco local de typedefs
    SAMPLES = ("FUN_00100520", "FUN_001023c0", "FUN_00109330")

    def compile(self, source: Path, output: Path) -> tuple[bool, str]:
        flags = permute.probe.flags_for(source.stem)
        return permute.permuter_compile.compile_object(source, output, COMPILERS, flags)

    def code(self, obj: Path, name: str):
        body, relocs, _real, _syms = permute.probe.object_function(obj, name)
        return body, relocs

    def test_common_h_does_not_change_any_byte(self):
        tree = Tree(self)
        for name in self.SAMPLES:
            original = ROOT / "decomp/src" / f"{name}.c"
            converted = tree.write(f"{name}.c", convert(original.read_text(encoding="utf-8")))
            before, after = tree.root / f"{name}.a.o", tree.root / f"{name}.b.o"
            for source, obj in ((original, before), (converted, after)):
                ok, err = self.compile(source, obj)
                self.assertTrue(ok, err)
            self.assertEqual(self.code(before, name), self.code(after, name), name)

    def test_layout_macros_work_on_ee_gcc(self):
        tree = Tree(self)
        struct = COMMON + "typedef struct { char pad[0x58]; s64 f58; char *p; } Obj;\n"
        good = tree.write("good.c", struct + "JLH_ASSERT_OFFSET(Obj, p, 0x60);\nJLH_ASSERT_SIZE(Obj, 0x68);\n"
                          "int f(void) { return 0; }\n")
        bad = tree.write("bad.c", struct + "JLH_ASSERT_OFFSET(Obj, p, 0x5C);\nint f(void) { return 0; }\n")
        ok, err = self.compile(good, tree.root / "good.o")
        self.assertTrue(ok, err)
        self.assertFalse(self.compile(bad, tree.root / "bad.o")[0])

    def test_permuter_base_is_preprocessed_only_with_includes(self):
        tree = Tree(self)
        with_include = tree.write("a.c", CLEAN)
        plain = tree.write("b.c", DIRTY)
        permute.write_base(with_include, tree.root / "base_a.c", COMPILERS)
        permute.write_base(plain, tree.root / "base_b.c", COMPILERS)
        text = (tree.root / "base_a.c").read_text(encoding="utf-8")
        self.assertNotIn("#include", text)
        self.assertIn("typedef long s64", text)
        self.assertEqual((tree.root / "base_b.c").read_bytes(), plain.read_bytes())


if __name__ == "__main__":
    unittest.main()
