from __future__ import annotations

import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tests.test_relocatable_c_padding import CODE, END, NAME, START, make_object
from decomp.tools import match_newlib as mn

rc, probe = mn.rc, mn.probe
R26, HI, LO = probe.R_MIPS_26, probe.R_MIPS_HI16, probe.R_MIPS_LO16
BASE = mn.LIBC_START


def words(*values: int) -> bytes:
    return struct.pack(f"<{len(values)}I", *values)


def asm(*names: str) -> str:
    return "".join(f"\t.ent\t{n}\n{n}:\n\tjr\t$31\n\t.end\t{n}\n" for n in names)


def func(name: str, body: bytes, relocs=()) -> dict:
    return {"name": name, "value": 0, "body": body, "relocs": list(relocs)}


def reloc(off: int, kind: int, symbol: str, where: str = "extern", section: bool = False) -> dict:
    return {"off": off, "type": kind, "symbol": symbol, "kind": where, "section": section}


def census(*starts: int, size: int = 8, status: str = "asm") -> list[dict]:
    return [{"name": f"func_{s:08X}", "start": s, "size": size, "status": status} for s in starts]


def memory(content: dict):
    return lambda start, end: content.get(start, b"\xff" * (end - start))


class MatchTests(unittest.TestCase):
    def run_one(self, f, places, content, newlib_map=None):
        return mn.match([("libc/x.c", [f], asm(f["name"]))], places, memory(content), newlib_map or {})[0]

    def test_match_and_difference(self):
        body = words(0x03E00008, 0x24020001)
        row = self.run_one(func("f", body), census(BASE), {BASE: body})
        self.assertEqual((row["result"], row["address"], row["game"]), (mn.OK, BASE, f"func_{BASE:08X}"))
        row = self.run_one(func("f", body), census(BASE), {BASE: words(0x03E00008, 0x24020002)})
        self.assertEqual((row["result"], row["reason"]), (mn.FAIL, "bytes não encontrados"))

    def test_only_asm_functions_inside_libc(self):
        body = words(1, 2)
        for places in (census(BASE, status="c"), census(mn.LIBC_END)):
            row = self.run_one(func("f", body), places, {places[0]["start"]: body})
            self.assertEqual(row["result"], mn.FAIL)

    def test_ambiguity_is_rejected_and_map_resolves_it(self):
        body = words(1, 2)
        content = {BASE: body, BASE + 8: body}
        row = self.run_one(func("f", body), census(BASE, BASE + 8), content)
        self.assertEqual(row["result"], mn.FAIL)
        self.assertIn("ambíguo", row["reason"])
        row = self.run_one(func("f", body), census(BASE, BASE + 8), content, {"f": (BASE + 8, "func_x")})
        self.assertEqual((row["result"], row["address"]), (mn.OK, BASE + 8))

    def test_two_symbols_on_one_address(self):
        body = words(1, 2)
        rows = mn.match([("libc/x.c", [func("f", body), func("g", body)], asm("f", "g"))],
                        census(BASE), memory({BASE: body}), {})
        self.assertEqual([r["result"] for r in rows], [mn.FAIL, mn.FAIL])

    def test_call_target(self):
        f = func("f", words(0x0C000000, 0), [reloc(0, R26, "g")])
        content = {BASE: words(0x0C000000 | (0x00380000 >> 2), 0)}
        row = self.run_one(f, census(BASE), content, {"g": (0x00380000, "func_g")})
        self.assertEqual(row["result"], mn.OK)
        row = self.run_one(f, census(BASE), content, {"g": (0x00380010, "func_g")})
        self.assertIn("destino errado", row["reason"])
        row = self.run_one(f, census(BASE), content)
        self.assertIn("destino desconhecido", row["reason"])

    def test_caller_of_a_rejected_function_is_rejected(self):
        caller = func("a", words(0x0C000000, 0), [reloc(0, R26, "b")])
        callee = func("b", words(0x0C000000, 1), [reloc(0, R26, "unknown")])
        content = {BASE: words(0x0C000000 | ((BASE + 8) >> 2), 0), BASE + 8: words(0x0C000000, 1)}
        rows = mn.match([("libc/x.c", [caller, callee], asm("a", "b"))],
                        census(BASE, BASE + 8), memory(content), {})
        self.assertEqual([r["result"] for r in rows], [mn.FAIL, mn.FAIL])

    def test_hi_lo_pair_with_negative_low_part(self):
        f = func("f", words(0x3C020000, 0x8C420004), [reloc(0, HI, "d"), reloc(4, LO, "d")])
        content = {BASE: words(0x3C02003B, 0x8C428004)}  # 0x003A8004 = d + 4
        self.assertEqual(self.run_one(f, census(BASE), content, {"d": (0x003A8000, "D_x")})["result"], mn.OK)
        row = self.run_one(f, census(BASE), content, {"d": (0x003B073C, "D_x")})
        self.assertIn("destino errado", row["reason"])

    def test_object_own_data_is_rejected(self):
        f = func("f", words(0x3C020000, 0x8C420000),
                 [reloc(0, HI, ".rodata", "data", True), reloc(4, LO, ".rodata", "data", True)])
        row = self.run_one(f, census(BASE), {BASE: words(0x3C02003B, 0x8C420000)})
        self.assertIn("dado próprio", row["reason"])

    def test_missing_symbol_in_assembly(self):
        body = words(1, 2)
        row = mn.match([("libc/x.c", [func("f", body)], asm("other"))], census(BASE), memory({BASE: body}), {})[0]
        self.assertIn("símbolo ausente", row["reason"])

    def test_apply_writes_rows_map_and_skipped(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            c_list = root / "decomp/src/functions.tsv"
            c_list.parent.mkdir(parents=True)
            c_list.write_text("", encoding="utf-8")
            results = [{"result": mn.OK, "address": BASE, "size": 8, "game": "func_a", "symbol": "__mcmp",
                        "source": "libc/stdlib/mprec.c", "reason": "", "flags": "-O2 -G0 -DX"},
                       {"result": mn.FAIL, "address": BASE + 8, "game": "func_b", "symbol": "_Bfree",
                        "source": "libc/stdlib/mprec.c", "reason": "destino desconhecido: x"}]
            places = [{"name": "func_a", "start": BASE, "size": 8, "status": "asm"},
                      {"name": "func_b", "start": BASE + 8, "size": 8, "status": "asm"}]
            args = (results, c_list, root / "map.tsv", root / "skipped.tsv", root / "third_party/newlib-1.8.2",
                    root / "flags.tsv", places)
            self.assertEqual(mn.apply(*args), 1)
            self.assertEqual(mn.apply(*args), 0)  # repetir não duplica
            (row,) = list(rc.rows(c_list))
            self.assertEqual(row[3], "../../third_party/newlib-1.8.2/libc/stdlib/mprec.c::__mcmp")
            self.assertEqual(rc.load_newlib_map(root / "map.tsv"), {"__mcmp": (BASE, "func_a")})
            self.assertEqual((root / "skipped.tsv").read_text(encoding="utf-8").splitlines(),
                             ["func_b\tnewlib-1.8.2\t_Bfree: destino desconhecido: x\tferramenta"])
            self.assertEqual(probe.load_function_flags(root / "flags.tsv"), {"func_a": "-O2 -G0 -DX"})

    def test_relocations_separate_identical_bytes_even_in_chains(self):
        # a e b têm os mesmos bytes; só o destino chamado diz quem é quem. c depende de a, ainda indeciso
        # na primeira volta porque aparece antes no objeto.
        call = words(0x0C000000, 0)
        jal = lambda target: words(0x0C000000 | (target >> 2), 0)
        c = func("c", words(0x0C000000, 7), [reloc(0, R26, "a")])
        a = func("a", call, [reloc(0, R26, "x")])
        b = func("b", call, [reloc(0, R26, "y")])
        content = {BASE: jal(0x00300000), BASE + 8: jal(0x00300100),
                   BASE + 16: words(0x0C000000 | (BASE >> 2), 7)}
        rows = mn.match([("libc/x.c", [c, a, b], asm("a", "b", "c"))], census(BASE, BASE + 8, BASE + 16),
                        memory(content), {"x": (0x00300000, "func_x"), "y": (0x00300100, "func_y")})
        self.assertEqual([(r["result"], r["address"]) for r in rows],
                         [(mn.OK, BASE + 16), (mn.OK, BASE), (mn.OK, BASE + 8)])

    def test_mapped_symbol_wins_a_shared_address_and_rejection_keeps_the_place(self):
        body = words(1, 2)
        rows = mn.match([("libc/x.c", [func("f", body), func("g", body)], asm("f", "g"))],
                        census(BASE), memory({BASE: body}), {"g": (BASE, f"func_{BASE:08X}")})
        self.assertEqual([r["result"] for r in rows], [mn.FAIL, mn.OK])
        f = func("f", words(0x0C000000, 0), [reloc(0, R26, "g")])
        row = self.run_one(f, census(BASE), {BASE: words(0x0C000004, 0)})
        self.assertEqual((row["address"], row["game"]), (BASE, f"func_{BASE:08X}"))
        self.assertIn("referência 0x00000010", row["reason"])

    def test_skipped_categories(self):
        places = census(mn.SONY_MEM[0], mn.LIBC_END - 8)
        lines = [line for _name, line in mn.skipped_lines([], places)]
        self.assertTrue(lines[0].endswith("asm_permanente"))
        self.assertTrue(lines[1].endswith("codegen"))

    def test_makefile_variants(self):
        self.assertEqual(mn.unit_flags("libc/stdlib/rand.c"), ["-O2 -G0"])
        self.assertIn("-O2 -G0 -DINTERNAL_NEWLIB -DDEFINE_CALLOC", mn.unit_flags("libc/stdlib/mallocr.c"))

    def test_copy_only_sources_and_opened_headers(self):
        with tempfile.TemporaryDirectory() as tmp:
            newlib, dest = Path(tmp, "newlib"), Path(tmp, "third_party")
            for name in ("libc/stdlib/a.c", "libc/include/used.h", "libc/include/unused.h", "../shim.h"):
                path = newlib / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(b"x\r\n")
            deps = mn.parse_dependencies(f"a.o: \\\n {newlib}/libc/stdlib/a.c \\\n {newlib}/libc/include/used.h "
                                         f"\\\n {Path(tmp, 'shim.h')}\n")
            copied = mn.copy_sources([{"result": mn.OK, "source": "libc/stdlib/a.c"}], newlib, dest,
                                     lambda _source, _flags: deps)
            self.assertEqual(copied, ["libc/include/used.h", "libc/stdlib/a.c"])
            self.assertEqual((dest / "libc/stdlib/a.c").read_bytes(), b"x\r\n")

    def test_sources_skip_machine_directories(self):
        with tempfile.TemporaryDirectory() as tmp:
            for name in ("libc/stdlib/rand.c", "libc/machine/sh/memcpy.c", "libc/sys/go32/abort.c"):
                path = Path(tmp, name)
                path.parent.mkdir(parents=True)
                path.write_text("", encoding="utf-8")
            self.assertEqual([p.name for p in mn.library_sources(Path(tmp))], ["rand.c"])


UNIT = """\t.rdata
$LC0:
\t.ascii\t"x\\000"
\t.text
\t.globl\t_Bfree
\t.ent\t_Bfree
_Bfree:
\tbeq\t$5,$0,$L2
\tjal\t_free_r
$L2:
\tj\t$31
\t.end\t_Bfree
\t.globl\t__mcmp
\t.ent\t__mcmp
__mcmp:
\tlui\t$2,%hi($LC0)
\tj\t$31
\t.end\t__mcmp
"""


class SectionTests(unittest.TestCase):
    def test_third_party_object_is_trimmed_and_aligned_to_4(self):
        """O objeto de uma fonte de terceiros passa pelo mesmo aparo das funções do jogo."""
        for padding in (0, 4):  # com laço .p2align a seção sai com alinhamento 8, acolchoada ou não
            with self.subTest(padding=padding), tempfile.TemporaryDirectory() as tmp:
                def assemble(_assembler, _s, o_path, padding=padding):
                    o_path.write_bytes(make_object(CODE + bytes(padding)))
                    return True, ""

                unit = "\t.ent\tf\nf:\n\tj\t$31\n\t.end\tf\n"
                with mock.patch.object(rc, "compile_unit", return_value=unit), \
                        mock.patch.object(rc.probe, "sn_assemble", assemble):
                    rc.build_third_party({"assembler": "as"}, NAME, START, Path("f.c"), "f", "-O2", Path(tmp), {},
                                         END - START)
                self.assertIsNone(rc.check_object(NAME, Path(tmp, f"{NAME}.o"), START, END))

    def test_marker_symbols_are_not_functions(self):
        self.assertIn("gcc2_compiled.", mn.MARKERS)
        self.assertIn("__gnu_compiled_c", mn.MARKERS)

    def test_offset_in_game_name_is_folded(self):
        unit = "\t.ent\tf\nf:\n\tlui\t$2,%hi(_ctype_+1)\n\taddiu\t$2,$2,%lo(_ctype_+5)\n\t.end\tf\n"
        out = rc.extract_function(unit, "f", {"_ctype_": "D_003F5A81-1"}, ".t")
        self.assertIn("%hi(D_003F5A81)", out)
        self.assertIn("%lo(D_003F5A81+4)", out)


class VersionedNewlibTests(unittest.TestCase):
    def test_promoted_rows_have_sources_and_map_entries(self):
        mapped = rc.load_newlib_map()
        rows = [(n, s, src) for n, s, _e, src in rc.rows(mn.ROOT / "decomp/src/functions.tsv") if rc.split_source(src)[1]]
        self.assertTrue(rows)
        for name, start, src in rows:
            path, symbol = rc.split_source(src)
            self.assertTrue((mn.ROOT / "decomp/src" / path).is_file(), path)
            self.assertEqual(mapped[symbol], (start, name))

    def test_third_party_matches_origin_list(self):
        root = mn.ROOT / "third_party/newlib-1.8.2"
        listed = {line[3:-1] for line in (root / "ORIGIN.md").read_text(encoding="utf-8").splitlines()
                  if line.startswith("- `")}
        present = {p.relative_to(root).as_posix() for p in root.rglob("*") if p.is_file()} - {"ORIGIN.md"}
        self.assertEqual(listed, present)


class ExtractTests(unittest.TestCase):
    def test_only_requested_symbol_with_game_names(self):
        out = rc.extract_function(UNIT, "_Bfree", {"_Bfree": "func_0037E208", "_free_r": "func_f"}, ".text.code_x")
        self.assertIn('.section .text.code_x, "ax",@progbits', out)
        self.assertIn("func_0037E208:", out)
        self.assertIn("jal\tfunc_f", out)
        self.assertNotIn("__mcmp", out)
        self.assertNotIn("_Bfree", out)

    def test_own_data_and_absent_symbol(self):
        with self.assertRaisesRegex(ValueError, "dado próprio"):
            rc.extract_function(UNIT, "__mcmp", {}, ".t")
        with self.assertRaisesRegex(ValueError, "ausente"):
            rc.extract_function(UNIT, "_Balloc", {}, ".t")

    def test_file_is_compiled_once(self):
        calls = []

        def fake(_compiler, _source, _flags, out, _mode, extra):
            calls.append(extra)
            out.write_text(UNIT, encoding="utf-8")
            return True, ""

        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(probe, "compile_s", side_effect=fake):
            source = Path(tmp, "libc/stdlib/mprec.c")
            for _ in range(2):
                rc.compile_unit({}, source, "-O2 -G0", Path(tmp, "w"))
        self.assertEqual(len(calls), 1)
        self.assertEqual(calls[0][0], "-nostdinc")


if __name__ == "__main__":
    unittest.main()
