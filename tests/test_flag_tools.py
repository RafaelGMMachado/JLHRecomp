"""Plano B do probe_compile, function_flags.py (add/remove/check), --flags do diff_function e flag_survey."""
from __future__ import annotations

import contextlib
import io
import json
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from decomp.tools import diff_function, flag_survey, function_flags as ff, probe_compile as probe

ROOT = Path(__file__).resolve().parents[1]
REAL = "FUN_001abf10"  # uma das exceções versionadas: só casa com o plano B
O2 = "-O2 -G8"


class FakeToolchain:
    """try_flags simulado: `matching[função]` é o conjunto de flags que casam."""

    def __init__(self, matching: dict[str, set[str]]):
        self.matching = matching
        self.seen: list[str] = []

    def __call__(self, cand, src, name, ref, flags, workdir):
        self.seen.append(flags)
        ok = flags in self.matching.get(name, set())
        diffs = 0 if ok else (6 if flags == probe.PINNED_FLAGS else 1)
        cmp = {"match": ok, "diffs": diffs, "first": [], "got_words": 2, "ref_words": 2}
        return {"compiler": cand["id"], "flags": flags, "status": "BATE" if ok else "difere", **cmp}, cmp, Path("a.s")


class FallbackTests(unittest.TestCase):
    def run_main(self, matching, *extra, function="f", exceptions=None):
        fake = FakeToolchain({function: matching})
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as tmp, \
             mock.patch.object(probe, "load_function_flags", lambda *a: dict(exceptions or {})), \
             mock.patch.object(probe, "flags_for", lambda n: (exceptions or {}).get(n, probe.PINNED_FLAGS)), \
             mock.patch.object(probe, "reference_bytes", lambda *a: bytes(8)), \
             mock.patch.object(probe, "candidates", lambda *a: [{"id": "fake"}]), \
             mock.patch.object(probe, "try_flags", fake), contextlib.redirect_stdout(out):
            code = probe.main(["--source", "x.c", "--function", function, "--start", "0", "--end", "8", "--elf", "x",
                               "--workdir", tmp, *extra])
        return code, fake.seen, out.getvalue()

    def test_fallback_flags_constant(self):
        self.assertEqual(probe.FALLBACK_FLAGS, [O2])

    def test_pinned_match_does_not_try_fallback(self):
        code, seen, out = self.run_main({probe.PINNED_FLAGS})
        self.assertEqual((code, seen), (0, [probe.PINNED_FLAGS]))
        self.assertIn(f"FLAGS_USADAS: {probe.PINNED_FLAGS}\n", out)

    def test_fallback_matches(self):
        code, seen, out = self.run_main({O2})
        self.assertEqual((code, seen), (0, [probe.PINNED_FLAGS, O2]))
        self.assertIn(f"BATE: fake [{O2}]\n", out)
        self.assertIn(f"FLAGS_USADAS: {O2}\n", out)

    def test_closest_stays_pinned_when_nothing_matches(self):
        code, seen, out = self.run_main(set())
        self.assertEqual((code, seen), (1, [probe.PINNED_FLAGS, O2]))
        self.assertIn(f"Mais próxima: fake [{probe.PINNED_FLAGS}]", out)
        self.assertNotIn("FLAGS_USADAS", out)

    def test_no_fallback_option(self):
        code, seen, _ = self.run_main({O2}, "--no-fallback")
        self.assertEqual((code, seen), (1, [probe.PINNED_FLAGS]))

    def test_explicit_flags_have_no_fallback(self):
        code, seen, _ = self.run_main({O2}, "--flags", "-O1 -G0")
        self.assertEqual((code, seen), (1, ["-O1 -G0"]))

    def test_existing_exception_has_no_fallback(self):
        table = probe.load_function_flags()
        code, seen, out = self.run_main({table[REAL]}, function=REAL, exceptions=table)
        self.assertEqual((code, seen), (0, [O2]))
        self.assertIn(f"FLAGS_USADAS: {O2}", out)


class FunctionFlagsTests(unittest.TestCase):
    HEADER = "# cabeçalho\n# segunda linha\n"

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.path = self.root / "function_flags.tsv"
        self.path.write_text(self.HEADER, encoding="utf-8")
        self.c_list = self.root / "functions.tsv"
        self.c_list.write_text("b 0x200 0x208 b.c\nz 0x100 0x108 z.c\n", encoding="utf-8")
        self.census = self.root / "functions.json"
        self.census.write_text(json.dumps({"functions": [{"name": "m", "start": "0x00000180"}]}), encoding="utf-8")
        self.kw = {"path": self.path, "c_list": self.c_list, "census": self.census}

    def text(self):
        return self.path.read_text(encoding="utf-8")

    def test_add_orders_by_address_updates_and_keeps_header(self):
        for name in ("b", "m", "z"):
            ff.add(name, O2, **self.kw)
        self.assertEqual(self.text(), self.HEADER + f"z\t{O2}\nm\t{O2}\nb\t{O2}\n")
        ff.add("m", "-O1  -G0", **self.kw)
        self.assertEqual(self.text(), self.HEADER + f"z\t{O2}\nm\t-O1 -G0\nb\t{O2}\n")

    def test_add_refuses_pinned_flag_and_unknown_function(self):
        for flags in (probe.PINNED_FLAGS, "  -G8   -Os ", ""):
            with self.assertRaises(SystemExit, msg=flags):
                ff.add("b", flags, **self.kw)
        with self.assertRaises(SystemExit):
            ff.add("nao_existe", O2, **self.kw)
        self.assertEqual(self.text(), self.HEADER)

    def test_remove(self):
        ff.add("b", O2, **self.kw)
        ff.add("z", O2, **self.kw)
        ff.remove("b", **self.kw)
        self.assertEqual(self.text(), self.HEADER + f"z\t{O2}\n")
        with self.assertRaises(SystemExit):
            ff.remove("b", **self.kw)

    def test_versioned_file_round_trip(self):
        original = probe.FUNCTION_FLAGS.read_text(encoding="utf-8-sig")
        self.path.write_text(original, encoding="utf-8")
        ff.remove(REAL, path=self.path)
        self.assertNotIn(REAL, probe.load_function_flags(self.path))
        ff.add(REAL, O2, path=self.path)
        self.assertEqual(self.text().splitlines(), original.splitlines())

    def test_cli_accepts_flags_starting_with_dash(self):
        seen = []
        with mock.patch.object(ff, "add", lambda *a: seen.append(a)), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(ff.main(["add", REAL, O2]), 0)
        self.assertEqual(seen, [(REAL, O2)])

    def check(self, matching, table):
        self.path.write_text(table, encoding="utf-8")
        elf = self.root / "elf"
        elf.write_bytes(b"")
        with mock.patch.object(ff.probe, "candidates", lambda *a: [{"id": probe.PINNED_COMPILER}]), \
             mock.patch.object(ff.probe, "reference_bytes", lambda *a: bytes(8)), \
             mock.patch.object(ff.probe, "try_flags", FakeToolchain(matching)):
            return ff.check(elf, jobs=2, path=self.path, c_list=self.c_list)

    def test_check(self):
        table = f"z\t{O2}\n"
        self.assertEqual(self.check({"z": {O2}}, table), [])
        self.assertIn("desnecessária", self.check({"z": {O2, probe.PINNED_FLAGS}}, table)[0])
        self.assertIn("não casa", self.check({}, table)[0])
        self.assertIn("não está em", self.check({}, f"fora\t{O2}\n")[0])


class DiffFunctionFlagsTests(unittest.TestCase):
    def test_flags_option_overrides_table(self):
        seen = []

        def compile_s(cand, src, flags, out, mode="-S"):
            seen.append(flags)
            return False, "parado"

        for extra, expected in (([], O2), (["--flags=-O1 -G0"], "-O1 -G0")):
            with tempfile.TemporaryDirectory() as tmp, \
                 mock.patch.object(diff_function.probe, "candidates", lambda *a: [{"id": probe.PINNED_COMPILER}]), \
                 mock.patch.object(diff_function.probe, "compile_s", compile_s), \
                 mock.patch("sys.argv", ["diff", REAL, f"{REAL}.c", "--workdir", tmp, *extra]), \
                 self.assertRaises(SystemExit):
                diff_function.main()
            self.assertEqual(seen.pop(), expected)


class FlagSurveyTests(unittest.TestCase):
    FUNCS = [("d", 0x400, 0x410, "d.c"), ("a", 0x100, 0x110, "a.c"), ("b", 0x200, 0x210, "b.c"),
             ("c", 0x300, 0x310, "c.c"), (REAL, 0x500, 0x510, "r.c"), ("n", 0x600, 0x610, "n.c")]
    MATCHING = {"a": {probe.PINNED_FLAGS}, "b": {probe.PINNED_FLAGS, O2}, "c": {O2},
                "d": {probe.PINNED_FLAGS}, REAL: {O2}}

    def results(self):
        def matcher(fn, flags):
            ok = flags in self.MATCHING.get(fn[0], set())
            return ok, "" if ok else "difere"

        return flag_survey.survey(self.FUNCS, matcher, jobs=3)

    def test_classification_in_address_order(self):
        self.assertEqual([(r["name"], r["class"]) for r in self.results()],
                         [("a", "so_Os"), ("b", "ambas"), ("c", "so_O2"), ("d", "so_Os"), (REAL, "so_O2"),
                          ("n", "nenhuma")])

    def test_ranges_boundaries_and_asm_count(self):
        first, second = flag_survey.candidate_ranges(self.results(), [0x120, 0x250, 0x350, 0x520])
        self.assertEqual((first["first"]["name"], first["last"]["name"], first["before"]["name"],
                          first["after"]["name"]), ("b", "c", "a", "d"))
        self.assertEqual((first["asm"], first["asm_between"]), (1, 3))
        self.assertEqual((second["first"]["name"], second["after"]), (REAL, None))

    def test_report(self):
        results = self.results()
        report = flag_survey.render_md(results, [])
        self.assertIn("| `so_O2` | 2 |", report)
        self.assertIn("`nenhuma` (a investigar", report)
        self.assertNotIn("Sem fronteiras", report)
        no_os = [r for r in results if r["class"] != "so_Os"]
        self.assertIn("Sem fronteiras", flag_survey.render_md(no_os, []))
        self.assertIn(f"{REAL}\t0x00000500\t0x00000510\tso_O2\n", flag_survey.render_tsv(results))


class VersionedSurveyTests(unittest.TestCase):
    def test_exceptions_are_the_only_so_o2_and_nothing_is_unmatched(self):
        rows = [ln.split("\t") for ln in (ROOT / "docs/matching/flag_survey.tsv").read_text(encoding="utf-8").splitlines()
                if ln and not ln.startswith("#")]
        # O mapa é um retrato: funções promovidas depois não entram, então só se exige o que ele já listou.
        self.assertEqual([r[3] for r in rows if r[3] == "nenhuma"], [])
        self.assertLessEqual({r[0] for r in rows if r[3] == "so_O2"}, set(probe.load_function_flags()))


if __name__ == "__main__":
    unittest.main()
