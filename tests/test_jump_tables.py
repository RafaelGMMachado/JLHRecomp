"""Funções com tabela de saltos (jtbl_) no build relocável."""
from __future__ import annotations

import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from tests.asm_support import ensure_asm as setUpModule  # noqa: F401

from decomp.tools import relocatable_c as rc
from decomp.tools import tool_paths
from decomp.tools.relocatable_link import sectionize_text

ROOT = Path(__file__).resolve().parents[1]
jt = rc.jt  # a mesma instância que o relocatable_c usa
COMPILERS = tool_paths.compilers_dir()
HAS_TOOLCHAIN = (COMPILERS / "ee-gcc2.95.3-136").is_dir()
REAL = ("func_0015CDD8", "FUN_001df2f0", "FUN_001c87a0")


def table_block(name: str, entries: list[str], padding: int = 0) -> str:
    words = [f"    /* 0 00000000 00000000 */ .word {e}\n" for e in entries + ["0x00000000"] * padding]
    return f".align 3\nnonmatching {name}\n\ndlabel {name}\n" + "".join(words) + f"enddlabel {name}\n\n"


def game_body(name: str, start: int, refs: list[tuple[int, str, str]]) -> str:
    lines = [f"nonmatching {name}, 0x40\n\nglabel {name}\n"]
    for off, op, table in refs:
        lines.append(f"    /* {off:X} {start + off:08X} 00000000 */  {op}($v0, %{'hi' if op == 'lui' else 'lo'}({table}))\n")
    return "".join(lines) + f"endlabel {name}\n\n"


def elf_object(function: str, words: list[int], text_relocs, rodata_words: list[int], rodata_relocs) -> bytes:
    """ELF32 REL mínimo. Relocações: (deslocamento, 'text'|'rodata'|nome externo, tipo)."""
    names = ["", ".text", ".rodata", ".rel.text", ".rel.rodata", ".symtab", ".strtab", ".shstrtab"]
    strtab = bytearray(b"\0")

    def string(text: str) -> int:
        pos = len(strtab)
        strtab.extend(text.encode() + b"\0")
        return pos

    externals = sorted({t for _o, t, _k in text_relocs if t not in ("text", "rodata")})
    # símbolos: nulo, seção .text, seção .rodata, a função, externos
    symbols = [(0, 0, 0, 0), (0, 0, 3, 1), (0, 0, 3, 2), (string(function), 0, 0x12, 1)]
    symbols += [(string(name), 0, 0x10, 0) for name in externals]
    index = {"text": 1, "rodata": 2, **{name: 4 + i for i, name in enumerate(externals)}}
    pack = lambda values: b"".join(struct.pack("<I", v) for v in values)
    rel = lambda relocs: b"".join(struct.pack("<II", off, index[t] << 8 | kind) for off, t, kind in relocs)
    shstr = b"".join(n.encode() + b"\0" for n in names)
    bodies = [b"", pack(words), pack(rodata_words), rel(text_relocs), rel(rodata_relocs),
              b"".join(struct.pack("<IIIBBH", n, v, 0, info, 0, sec) for n, v, info, sec in symbols),
              bytes(strtab), shstr]
    types, links, infos = [0, 1, 1, 9, 9, 2, 3, 3], [0, 0, 0, 5, 5, 6, 0, 0], [0, 0, 0, 1, 2, 3, 0, 0]
    blob, headers = bytearray(52), []
    for i, body in enumerate(bodies):
        name_offset = shstr.index(names[i].encode() + b"\0") if names[i] else 0
        headers.append(struct.pack("<10I", name_offset, types[i], 0, 0, len(blob), len(body), links[i], infos[i], 4, 0))
        blob += body
    struct.pack_into("<I", blob, 32, len(blob))
    struct.pack_into("<HHH", blob, 46, 40, len(headers), len(names) - 1)
    return bytes(blob) + b"".join(headers)


HI, LO, R32 = jt.R_MIPS_HI16, jt.R_MIPS_LO16, jt.R_MIPS_32


def two_ref_object(entries: list[int], name: str = "f") -> jt.Object:
    """Função de 0x20 bytes com %hi/%lo em +0 e +4 para uma tabela local."""
    data = elf_object(name, [0x3C020000, 0x24420000] + [0] * 6, [(0, "rodata", HI), (4, "rodata", LO)],
                      entries, [(4 * i, "text", R32) for i in range(len(entries))])
    return jt.Object(data, name)


SPEC = jt.Spec("f", ((0, "jtbl_00300000"), (4, "jtbl_00300000")), (("jtbl_00300000", (8, 0x10, 8)),))


class GameSideTests(unittest.TestCase):
    def test_targets_stop_at_padding_and_reject_odd_blocks(self):
        text = (table_block("jtbl_00300000", [".L00100008", ".L00100010"], padding=1)
                + table_block("jtbl_00300100", [".L00100008", "D_00400000"]))
        self.assertEqual(jt.table_targets(text), {"jtbl_00300000": [0x100008, 0x100010], "jtbl_00300100": None})

    def spec(self, entries, extra_asm="", refs=None, tables=()):
        refs = refs or [(0, "lui", "jtbl_00300000"), (4, "addiu", "jtbl_00300000")]
        body = game_body("f", 0x100000, refs)
        rodata = table_block("jtbl_00300000", entries) + "".join(tables)
        return jt.function_spec("f", 0x100000, 0x100040, body, jt.table_targets(rodata),
                                jt.table_users(body + extra_asm))

    def test_spec_has_offsets_relative_to_the_function(self):
        self.assertEqual(self.spec([".L00100008", ".L00100010", ".L00100008"]), SPEC)

    def test_more_than_one_table_is_supported(self):
        spec = self.spec([".L00100008"], refs=[(0, "lui", "jtbl_00300000"), (4, "addiu", "jtbl_00300000"),
                                               (8, "lui", "jtbl_00300100"), (12, "addiu", "jtbl_00300100")],
                         tables=[table_block("jtbl_00300100", [".L00100020"])])
        self.assertEqual(spec.tables, (("jtbl_00300000", (8,)), ("jtbl_00300100", (0x20,))))

    def test_shared_table_is_refused(self):
        other = game_body("g", 0x100040, [(0, "lui", "jtbl_00300000")])
        with self.assertRaisesRegex(ValueError, "compartilhada com g"):
            self.spec([".L00100008"], extra_asm=other)

    def test_target_outside_the_function_is_refused(self):
        with self.assertRaisesRegex(ValueError, "fora da função"):
            self.spec([".L00100040"])

    def test_missing_table_and_unknown_reference_are_refused(self):
        body = game_body("f", 0x100000, [(0, "lui", "jtbl_00300000")])
        with self.assertRaisesRegex(ValueError, "ausente"):
            jt.function_spec("f", 0x100000, 0x100040, body, {}, {})
        with self.assertRaisesRegex(ValueError, "fora de %hi/%lo"):
            jt.function_spec("f", 0x100000, 0x100040, "j jtbl_00300000\n", {}, {})


class RodataRewriteTests(unittest.TestCase):
    RODATA = (table_block("jtbl_00300000", [".L00100008", ".L00100010", ".L00100008"], padding=1)
              + table_block("jtbl_00300100", [".L00200000"]))

    def test_only_the_tables_of_c_functions_change(self):
        out = jt.rewrite_rodata(self.RODATA, [SPEC], [("f", 0x100000, 0x100020)])
        self.assertIn(".word f + 0x8\n", out)
        self.assertIn(".word f + 0x10\n", out)
        self.assertNotIn(".L001000", out)
        self.assertIn(".word 0x00000000\n", out)
        self.assertIn(table_block("jtbl_00300100", [".L00200000"]).strip(), out)

    def test_identity_without_c_functions(self):
        self.assertEqual(jt.rewrite_rodata(self.RODATA, [], []), self.RODATA)

    def test_label_left_inside_a_replaced_body_is_refused(self):
        with self.assertRaisesRegex(ValueError, r"\.L00200000"):
            jt.rewrite_rodata(self.RODATA, [SPEC], [("f", 0x100000, 0x100020), ("g", 0x200000, 0x200010)])

    def test_manifest_round_trip(self):
        replaced = [("f", 0x100000, 0x100020)]
        self.assertEqual(jt.load_manifest(jt.manifest([SPEC], replaced)), ([SPEC], replaced))


class LocalTableTests(unittest.TestCase):
    def test_equal_table_is_accepted(self):
        jt.check_local_tables(two_ref_object([8, 0x10, 8]), SPEC)

    def test_different_entry_is_refused(self):
        with self.assertRaisesRegex(ValueError, "entrada 1 jogo \\+0x10, C \\+0x14"):
            jt.check_local_tables(two_ref_object([8, 0x14, 8]), SPEC)

    def test_shorter_or_longer_table_is_refused(self):
        with self.assertRaisesRegex(ValueError, "ausente"):
            jt.check_local_tables(two_ref_object([8, 0x10]), SPEC)
        with self.assertRaisesRegex(ValueError, "além das do jogo"):
            jt.check_local_tables(two_ref_object([8, 0x10, 8, 0x18]), SPEC)

    def test_reference_at_another_instruction_is_refused(self):
        moved = jt.Spec("f", ((8, "jtbl_00300000"), (12, "jtbl_00300000")), SPEC.tables)
        with self.assertRaisesRegex(ValueError, "mesmas instruções"):
            jt.check_local_tables(two_ref_object([8, 0x10, 8]), moved)

    def test_compiler_table_is_removed_from_the_assembly(self):
        asm = ("\t.text\nf:\n\tlui\t$2,%hi($L9)\n\taddiu\t$2,$2,%lo($L9)\n$L2:\n\t.rdata\n\t.align\t3\n$L9:\n"
               "\t.word\t$L2\n\t.word\t$L4\n\t.word\t$L2\n\t.text\n$L4:\n\tj\t$31\n")
        out = jt.retarget_asm(asm, two_ref_object([8, 0x10, 8]), SPEC)
        self.assertIn("%hi(jtbl_00300000)", out)
        self.assertIn("%lo(jtbl_00300000)", out)
        self.assertNotIn(".rdata", out)
        self.assertNotIn(".word", out)
        self.assertIn("$L4:\n", out)


def switch_function(name: str, calls: str) -> str:
    cases = "".join(f"    case {i}: {calls}({i * 3 + 1}); break;\n" for i in range(6))
    return f"extern void a(int);\nextern void b(int);\nvoid {name}(int x)\n{{\n    switch (x) {{\n{cases}    }}\n}}\n"


TWO_SWITCHES = ("extern void a(int);\nvoid f(int x, int y)\n{\n"
                + "".join("    switch (%s) {\n" % v + "".join(f"    case {i}: a({base + i * 3}); break;\n"
                                                              for i in range(6)) + "    }\n"
                          for v, base in (("x", 1), ("y", 100))) + "}\n")


@unittest.skipUnless(HAS_TOOLCHAIN, "toolchain fixado indisponível")
class SyntheticSwitchBuildTests(unittest.TestCase):
    """relocatable_c.prepare com o compilador real e um "jogo" montado a partir do próprio objeto."""

    START = 0x100000

    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self._tmp.cleanup)
        self.root = Path(self._tmp.name)
        self.compiler = next(c for c in rc.probe.candidates(COMPILERS, ["sn-2.95.3-136"])
                             if c["id"] == "sn-2.95.3-136+loop6")

    def game_from_compiler(self, source: str):
        """(tamanho, refs, tabelas) que o compilador produz para `source`."""
        (self.root / "f.c").write_text(source, encoding="utf-8")
        s, o = self.root / "probe.s", self.root / "probe.o"
        self.assertTrue(rc.probe.compile_s(self.compiler, self.root / "f.c", rc.probe.PINNED_FLAGS, s, "-S")[0])
        self.assertTrue(rc.probe.sn_assemble(self.compiler["assembler"], s, o)[0])
        obj = jt.read_object(o, "f")
        refs, offsets = [], {}
        for off, (kind, shndx, field) in sorted(obj.local_references().items()):
            if kind == jt.R_MIPS_LO16:
                offsets[f"jtbl_{0x300000 + field:08X}"] = (shndx, field)
        names = sorted(offsets)
        tables = {}
        for name in names:
            tables[name] = obj.local_table(*offsets[name], 6)
            self.assertNotIn(None, tables[name])
        seen = 0
        for off, (kind, _shndx, _field) in sorted(obj.local_references().items()):
            table = names[seen]
            refs.append((off, "lui" if kind == jt.R_MIPS_HI16 else "addiu", table))
            seen += kind == jt.R_MIPS_LO16
        return len(obj.words()) * 4, refs, tables

    def prepare(self, size, refs, tables, cache=False, work="work"):
        asm = self.root / "text.s"
        asm.write_text(f'.section .text.code_{self.START:08x}, "ax",@progbits\n'
                       + game_body("f", self.START, refs), encoding="utf-8")
        rodata = self.root / "rodata.s"
        rodata.write_text("".join(table_block(n, [f".L{self.START + o:08X}" for o in offs])
                                  for n, offs in tables.items()), encoding="utf-8")
        (self.root / "functions.tsv").write_text(f"f {self.START:#x} {self.START + size:#x} f.c\n", encoding="utf-8")
        stats: dict = {}
        rc.prepare(asm, self.root / "functions.tsv", self.root, self.root / work, COMPILERS, False,
                   self.root / "cache" if cache else None, 1, stats, rodata)
        return self.root / work, rodata, stats

    def check_built(self, source):
        size, refs, tables = self.game_from_compiler(source)
        work, rodata, _ = self.prepare(size, refs, tables)
        obj = jt.read_object(work / "f.o", "f")
        self.assertEqual(obj.local_references(), {})
        self.assertEqual({off: s["name"] for off, s, _k, _w in obj.text_relocations() if s["name"].startswith("jtbl_")},
                         {off: table for off, _op, table in refs})
        self.assertFalse([s for s in obj.sections if s["name"] in (".rodata", ".rdata") and s["size"]])
        specs, replaced = jt.load_manifest((work / rc.JTBL_MANIFEST).read_text(encoding="utf-8"))
        out = jt.rewrite_rodata(rodata.read_text(encoding="utf-8"), specs, replaced)
        for offs in tables.values():
            for off in offs:
                self.assertIn(f".word f + 0x{off:X}\n", out)
        self.assertNotIn(".L001", out)
        return tables

    def test_switch_table_is_retargeted(self):
        self.assertEqual(len(self.check_built(switch_function("f", "a"))), 1)

    def test_two_tables_in_one_function(self):
        self.assertEqual(len(self.check_built(TWO_SWITCHES)), 2)

    def test_different_table_is_refused(self):
        size, refs, tables = self.game_from_compiler(switch_function("f", "a"))
        entries = tables["jtbl_00300000"]
        entries[0], entries[1] = entries[1], entries[0]
        with self.assertRaises(SystemExit) as cm:
            self.prepare(size, refs, tables)
        self.assertIn("difere de jtbl_00300000", str(cm.exception))

    def test_cache_hit_gives_the_same_object_and_game_tables_are_in_the_key(self):
        size, refs, tables = self.game_from_compiler(switch_function("f", "a"))
        first, _, st1 = self.prepare(size, refs, tables, cache=True, work="w1")
        second, _, st2 = self.prepare(size, refs, tables, cache=True, work="w2")
        self.assertEqual((st1["misses"], st2["hits"]), (1, 1))
        for name in ("f.o", "f.s", "f.section.s", rc.JTBL_MANIFEST):
            self.assertEqual((first / name).read_bytes(), (second / name).read_bytes(), name)
        tables["jtbl_00300000"].reverse()  # o jogo mudou: a entrada antiga não pode ser reaproveitada
        with self.assertRaises(SystemExit):
            self.prepare(size, refs, tables, cache=True, work="w3")


@unittest.skipUnless(HAS_TOOLCHAIN, "toolchain fixado indisponível")
class RealFunctionTests(unittest.TestCase):
    """As funções com switch promovidas: o C substitui o corpo e a tabela do jogo o segue."""

    def test_build_step_retargets_the_real_tables(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            sectionize_text(ROOT / "decomp/asm/cod/000000.s", root / "text.s")
            listed = (ROOT / "decomp/src/functions.tsv").read_text(encoding="utf-8-sig").splitlines()
            rows = [line for line in listed if line.split("\t")[0] in REAL]
            self.assertEqual(len(rows), len(REAL))
            (root / "functions.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8")
            rc.prepare(root / "text.s", root / "functions.tsv", ROOT / "decomp/src", root / "work", COMPILERS, False)
            specs, replaced = jt.load_manifest((root / "work" / rc.JTBL_MANIFEST).read_text(encoding="utf-8"))
            self.assertEqual(sorted(s.name for s in specs), sorted(REAL))
            rodata = rc.RODATA_ASM.read_text(encoding="utf-8")
            out = jt.rewrite_rodata(rodata, specs, replaced)
            before, starts = jt.table_targets(rodata), {name: start for name, start, _end in replaced}
            for spec in specs:
                for table, offsets in spec.tables:
                    # cada entrada reescrita resolve para o endereço original do jogo
                    self.assertEqual([starts[spec.name] + o for o in offsets], before[table])
                    block = out.split(f"dlabel {table}\n")[1].split("enddlabel")[0]
                    self.assertEqual(block.count(f".word {spec.name} + 0x"), len(offsets))
                    self.assertNotIn(".L", block)
            self.assertEqual(len(out.splitlines()), len(rodata.splitlines()))

    def diff(self, name: str, rodata: Path, workdir: Path):
        return subprocess.run(
            [sys.executable, str(ROOT / "decomp/tools/diff_function.py"), name, str(ROOT / f"decomp/src/{name}.c"),
             "--rodata", str(rodata), "--workdir", str(workdir)],
            cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")

    def test_diff_function_accepts_the_table_symbol_only_when_entries_match(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            for name in REAL:
                with self.subTest(name=name):
                    result = self.diff(name, rc.RODATA_ASM, root)
                    self.assertEqual(result.returncode, 0, result.stdout[-2000:] + result.stderr[-2000:])
            changed = root / "rodata.s"
            shutil.copyfile(rc.RODATA_ASM, changed)
            text = changed.read_text(encoding="utf-8")
            head, tail = text.split("\ndlabel jtbl_003D8890\n")
            changed.write_text(head + "\ndlabel jtbl_003D8890\n" + tail.replace(".L001DF330", ".L001DF388", 1),
                               encoding="utf-8")
            result = self.diff("FUN_001df2f0", changed, root)
            self.assertEqual(result.returncode, 1)
            self.assertIn("tabela de saltos: DIFERE", result.stdout)


if __name__ == "__main__":
    unittest.main()
