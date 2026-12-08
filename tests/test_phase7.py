"""Fase 7: mapa de codegen, validação do permuter e ferramentas decomp/tools/permute.py / permuter_compile.py.

Os testes que compilam usam a toolchain fixada e comparam com o asm do splat (não leem o ELF de
referência); são pulados se a toolchain não estiver instalada.
"""
from __future__ import annotations

import importlib.util
import re
import struct
import sys
import tempfile
import unittest
from pathlib import Path

from tests.asm_support import ensure_asm as setUpModule  # noqa: F401

from decomp.tools import tool_paths

ROOT = Path(__file__).resolve().parents[1]
TOOLS = tool_paths.tools_root()
COMPILERS = TOOLS / "compilers"
PS2DEV_AS = TOOLS / "ps2dev/ee/bin/mips64r5900el-ps2-elf-as.exe"
ASM = ROOT / "decomp/asm/cod/000000.s"
sys.path.insert(0, str(ROOT / "decomp" / "tools"))


def load(name: str):
    spec = importlib.util.spec_from_file_location(name, ROOT / "decomp" / "tools" / f"{name}.py")
    mod = importlib.util.module_from_spec(spec)
    assert spec and spec.loader
    sys.modules[name] = mod
    spec.loader.exec_module(mod)
    return mod


permute = load("permute")
pc = permute.permuter_compile
probe = pc.probe
diff_function = load("diff_function")


def table(path: Path, ncols: int) -> list[list[str]]:
    out = []
    for line in path.read_text(encoding="utf-8").splitlines():
        if line.strip() and not line.lstrip().startswith("#"):
            cols = [c.strip() for c in line.split("\t")]
            assert len(cols) >= ncols, line
            out.append(cols[:ncols])
    return out


# Regras do mapa e validações do permuter obsoletas: com a flag fixada o contraste/ponto de partida
# também casa. Saíram das tabelas; as pastas ficam como histórico.
PREVIOUS_FLAGS = "-O2 -G8"
OBSOLETE_RULES = {
    "goto-loop": ("FUN_00100ef8", 0x00100EF8, 0x00100F34),
    "vcall-dup-branch": ("FUN_00139980", 0x00139980, 0x001399B0),
    "reuse-temp": ("FUN_001a7560", 0x001A7560, 0x001A7578),
    "temp-per-store": ("FUN_001df700", 0x001DF700, 0x001DF72C),
    "goto-loop-align": ("FUN_00166640", 0x00166640, 0x001666A8),
}
OBSOLETE_PERMUTER = {
    "FUN_00109e68": (0x00109E68, 0x00109E9C),
    "FUN_00139980": (0x00139980, 0x001399B0),
    "FUN_00147e10": (0x00147E10, 0x00147E24),
}


def compiled_matches_asm(source: Path, name: str, start: int, end: int, flags: str | None = None) -> bool:
    """Compila com a toolchain fixada (ou a exceção da função) e compara com o asm do splat (relocações mascaradas)."""
    if not ASM.is_file():  # importado por outros módulos, que não passam pelo setUpModule daqui
        setUpModule()
    with tempfile.TemporaryDirectory() as tmp:
        o = Path(tmp) / "x.o"
        ok, err = pc.compile_object(source, o, COMPILERS, flags or probe.flags_for(name))
        if not ok:
            raise AssertionError(err)
        body, relocs, _real, _syms = probe.object_function(o, name)
        got_syms = diff_function.object_reloc_symbols(o, name)
    ref = b"".join(struct.pack("<I", w) for w in diff_function.asm_words(ASM, name)[: (end - start) // 4])
    # campos de relocação são mascarados na comparação; os símbolos (%hi/%lo/%gp_rel/jal) são conferidos à parte
    # `sym + 0xN`: símbolo base igual e adendo no campo REL (diff_function.reloc_symbol_ok)
    same_syms = all(
        diff_function.reloc_symbol_ok(sym, got_syms.get(off), relocs.get(off),
                                      int.from_bytes(body[off:off + 4], "little") if off + 4 <= len(body) else None)
        for off, sym in diff_function.asm_reloc_symbols(ASM, name).items())
    return probe.compare(ref, body, relocs)["match"] and same_syms


class TableTests(unittest.TestCase):
    def test_codegen_map_shape(self):
        rows = table(ROOT / "decomp/toolchain/codegen/map.tsv", 7)
        self.assertGreaterEqual(len(rows), 10)
        self.assertEqual(len({r[0] for r in rows}), len(rows), "ids repetidos")
        no_contrast = sum(r[5] == "-" for r in rows)
        self.assertLessEqual(no_contrast * 3, len(rows))
        doc = (ROOT / "docs/CODEGEN_MAP.md").read_text(encoding="utf-8")
        for id_, func, start, end, good, contrast, behavior in rows:
            with self.subTest(id=id_):
                self.assertTrue(behavior)
                self.assertLess(int(start, 16), int(end, 16))
                self.assertIn(f"`{id_}`", doc, "entrada sem seção em docs/CODEGEN_MAP.md")
                for src in (good, contrast):
                    if src != "-":
                        self.assertIn(func, (ROOT / src).read_text(encoding="utf-8"))

    def test_permuter_validation_shape(self):
        rows = table(ROOT / "decomp/toolchain/permuter/validation.tsv", 6)
        self.assertGreaterEqual(len(rows), 2)
        for func, start, end, initial, found, log in rows:
            with self.subTest(func=func):
                self.assertNotEqual((ROOT / initial).read_bytes(), (ROOT / found).read_bytes())
                text = (ROOT / log).read_text(encoding="utf-8")
                self.assertIn(func, text)
                self.assertRegex(text, r"base score = \d+")
                self.assertIn("score = 0", text)


    def test_obsolete_entries_left_the_tables_and_are_documented(self):
        ids = {r[0] for r in table(ROOT / "decomp/toolchain/codegen/map.tsv", 7)}
        funcs = {r[0] for r in table(ROOT / "decomp/toolchain/permuter/validation.tsv", 6)}
        self.assertFalse(ids & set(OBSOLETE_RULES))
        self.assertFalse(funcs & set(OBSOLETE_PERMUTER))
        doc = (ROOT / "docs/CODEGEN_MAP.md").read_text(encoding="utf-8")
        for id_ in OBSOLETE_RULES:
            section = doc.split(f"### `{id_}`", 1)[1].split("\n### ", 1)[0]
            self.assertIn("Obsoleta com -Os", section, id_)
        permuter_doc = (ROOT / "docs/PERMUTER.md").read_text(encoding="utf-8")
        for func in OBSOLETE_PERMUTER:
            self.assertIn(f"| `{func}` | obsoleta com -Os", permuter_doc)


class PermuteToolTests(unittest.TestCase):
    def test_function_block_and_target_source(self):
        start, size, body = permute.function_block(ASM, "FUN_0016b408")
        self.assertEqual((start, size), (0x0016B408, 0x1C))
        src = permute.target_source("FUN_0016b408", body)
        self.assertIn("glabel FUN_0016b408", src)
        self.assertIn("endlabel FUN_0016b408", src)
        self.assertNotIn("/*", src)
        self.assertNotIn("nonmatching", src)

    def test_asm_reloc_symbols_are_function_relative(self):
        syms = diff_function.asm_reloc_symbols(ASM, "FUN_0017ea30")
        self.assertEqual(syms, {0x10: "D_003F7D38", 0x18: "D_003F7D34"})

    def test_function_block_rejects_missing(self):
        with self.assertRaises(SystemExit):
            permute.function_block(ASM, "FUN_ffffffff")

    def test_best_output(self):
        with tempfile.TemporaryDirectory() as tmp:
            work = Path(tmp)
            for name in ("output-310-1", "output-0-2", "output-0-1", "output-x-1"):
                (work / name).mkdir()
                (work / name / "source.c").write_text(name, encoding="utf-8")
            score, path = permute.best_output(work)
            self.assertEqual(score, 0)
            self.assertEqual(path.parent.name, "output-0-1")

    @unittest.skipUnless(COMPILERS.is_dir() and PS2DEV_AS.is_file(), "toolchain ausente")
    def test_prepare_builds_matching_target(self):
        with tempfile.TemporaryDirectory() as tmp:
            work = Path(tmp) / "w"
            src = ROOT / "decomp/toolchain/permuter/FUN_0016b408/found.c"
            info = permute.prepare("FUN_0016b408", src, work, ASM, None, dict(permute.DEFAULTS))
            self.assertEqual(info["size"], 0x1C)
            for name in ("base.c", "target.o", "compile.sh", "settings.toml"):
                self.assertTrue((work / name).is_file(), name)
            settings = (work / "settings.toml").read_text(encoding="utf-8")
            self.assertIn('func_name = "FUN_0016b408"', settings)
            self.assertIn("objdump", settings)
            self.assertNotIn("mips:4300", settings)
            self.assertIn("permuter_compile.py", (work / "compile.sh").read_text(encoding="utf-8"))
            # o alvo montado do splat e o found.c compilado pelo wrapper têm os mesmos bytes
            target, trel, _r, _s = probe.object_function(work / "target.o", "FUN_0016b408")
            o = work / "cand.o"
            ok, err = pc.compile_object(src, o, COMPILERS)
            self.assertTrue(ok, err)
            got, grel, _r, _s = probe.object_function(o, "FUN_0016b408")
            self.assertTrue(probe.compare(target, got, grel)["match"])


@unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixada ausente")
class CompileTests(unittest.TestCase):
    def test_map_entries_match_and_contrasts_differ(self):
        for id_, func, start, end, good, contrast, _b in table(ROOT / "decomp/toolchain/codegen/map.tsv", 7):
            with self.subTest(id=id_):
                s, e = int(start, 16), int(end, 16)
                self.assertTrue(compiled_matches_asm(ROOT / good, func, s, e), good)
                if contrast != "-":
                    self.assertFalse(compiled_matches_asm(ROOT / contrast, func, s, e), contrast)

    def test_permuter_found_matches_initial_does_not(self):
        for func, start, end, initial, found, _log in table(ROOT / "decomp/toolchain/permuter/validation.tsv", 6):
            with self.subTest(func=func):
                s, e = int(start, 16), int(end, 16)
                self.assertFalse(compiled_matches_asm(ROOT / initial, func, s, e))
                self.assertTrue(compiled_matches_asm(ROOT / found, func, s, e))

    def test_obsolete_entries_only_differ_with_previous_flags(self):
        cases = [(ROOT / "decomp/toolchain/codegen" / i / "contrast.c", *row) for i, row in OBSOLETE_RULES.items()]
        cases += [(ROOT / "decomp/toolchain/permuter" / f / "initial.c", f, *row) for f, row in OBSOLETE_PERMUTER.items()]
        for source, func, s, e in cases:
            with self.subTest(source=str(source.relative_to(ROOT))):
                self.assertTrue(compiled_matches_asm(source, func, s, e))
                self.assertFalse(compiled_matches_asm(source, func, s, e, PREVIOUS_FLAGS))

    def test_phase7_roots_listed_and_compile(self):
        rows = {c[0]: c for c in (l.split("#", 1)[0].split() for l in
                (ROOT / "decomp/src/functions.tsv").read_text(encoding="utf-8-sig").splitlines()) if c}
        for root in ("FUN_001714e8", "FUN_0019b7f0", "FUN_0010a650", "FUN_0010a5e8", "FUN_0017ea30",
                     "FUN_0017d7f0", "FUN_001328d8", "FUN_0016b408"):
            with self.subTest(root=root):
                self.assertIn(root, rows)
                _n, start, end, src = rows[root]
                self.assertTrue(compiled_matches_asm(ROOT / "decomp/src" / src, root, int(start, 0), int(end, 0)))

    def test_early_extern_controls_gp_rel(self):
        """ps2eeas 1.8.19 só usa $gp em modo macro se o .extern veio antes do uso."""
        with tempfile.TemporaryDirectory() as tmp:
            cand = pc.pinned_candidate(COMPILERS)
            out = {}
            for tag, prefix, suffix in (("antes", "\t.extern D_A, 4\n", ""), ("depois", "", "\t.extern D_A, 4\n")):
                s = Path(tmp) / f"{tag}.s"
                s.write_text(prefix + "\t.text\n\t.globl f\n\t.ent f\nf:\n\tla\t$4,D_A\n\tj\t$31\n\t.end f\n" + suffix,
                             encoding="utf-8")
                o = Path(tmp) / f"{tag}.o"
                ok, err = probe.sn_assemble(cand["assembler"], s, o)
                self.assertTrue(ok, err)
                _body, relocs, _r, _s = probe.object_function(o, "f")
                out[tag] = sorted(relocs.values())
            self.assertEqual(out["antes"], [probe.R_MIPS_GPREL16])
            self.assertEqual(out["depois"], [probe.R_MIPS_HI16, probe.R_MIPS_LO16])


if __name__ == "__main__":
    unittest.main()
