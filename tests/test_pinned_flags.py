"""Flag fixada numa fonte só e exceções por função (decomp/config/function_flags.tsv)."""
from __future__ import annotations

import contextlib
import io
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from decomp.tools import permuter_compile, probe_compile as probe, relocatable_c as rc
from tests.test_relocatable_c_cache import FUNCS, Env

ROOT = Path(__file__).resolve().parents[1]
EXCEPTION = "-O2 -G8"
CONSUMERS = ("relocatable_c.py", "diff_function.py", "check_toolchain_probes.py", "permute.py", "permuter_compile.py")


class PinnedFlagTests(unittest.TestCase):
    def test_pinned_flag(self):
        self.assertEqual(probe.PINNED_FLAGS, "-Os -G8")

    def test_consumers_do_not_repeat_the_flag(self):
        for name in CONSUMERS:
            text = (ROOT / "decomp/tools" / name).read_text(encoding="utf-8")
            self.assertNotRegex(text, r"-O[0-9s] -G8", name)

    def test_versioned_exceptions_are_listed_functions(self):
        listed = {ln.split()[0] for ln in (ROOT / "decomp/src/functions.tsv").read_text(encoding="utf-8-sig").splitlines()
                  if ln.split("#")[0].strip()}
        table = probe.load_function_flags()
        third_party = {name for name, _s, _e, src in rc.rows(ROOT / "decomp/src/functions.tsv") if rc.split_source(src)[1]}
        game = {name: flags for name, flags in table.items() if name not in third_party}
        self.assertEqual(sorted(game), ["FUN_001abf10", "FUN_001b33e8", "FUN_001b3410", "func_001B6B90"])
        self.assertLessEqual(set(table), listed)
        self.assertEqual(set(game.values()), {EXCEPTION})
        for name in set(table) & third_party:  # variantes do Makefile do newlib: só acrescentam -D
            self.assertRegex(table[name], rf"^{rc.THIRD_PARTY_FLAGS}( -D\w+)+$", name)


class FunctionFlagsFileTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.path = self.root / "function_flags.tsv"

    def test_lookup_and_missing_file(self):
        self.assertEqual(probe.flags_for("f", self.path), probe.PINNED_FLAGS)
        self.path.write_text(f"# comentário\n\nf\t{EXCEPTION}\n", encoding="utf-8")
        self.assertEqual(probe.flags_for("f", self.path), EXCEPTION)
        self.assertEqual(probe.flags_for("g", self.path), probe.PINNED_FLAGS)

    def test_bad_or_repeated_lines_are_rejected(self):
        for text in ("f -O2 -G8\n", "f\t\n", "f\t-O2\textra\n", "f\t-O2\nf\t-Os\n"):
            self.path.write_text(text, encoding="utf-8")
            with self.assertRaises(SystemExit, msg=repr(text)):
                probe.load_function_flags(self.path)

    def test_build_uses_exception_and_cache_follows_it(self):
        env = Env(self.root)
        target = FUNCS[1][0]
        used: dict[str, str] = {}
        fake = env.compile_s

        def record(cand, src, flags, out, mode="-S"):
            ok = fake(cand, src, flags, out, mode)
            used[env.compiles[-1]] = flags
            return ok

        env.compile_s = record
        table: dict[str, str] = {}
        with mock.patch.object(rc.probe, "load_function_flags", lambda: dict(table)):
            env.run(self.root / "w1")
            self.assertEqual(set(used.values()), {probe.PINNED_FLAGS})
            env.compiles.clear()
            used.clear()
            table[target] = EXCEPTION
            env.run(self.root / "w2")
        self.assertEqual(env.compiles, [target])  # só a função com flag nova é recompilada
        self.assertEqual(used, {target: EXCEPTION})

    def test_probe_compile_main_picks_exception_by_function(self):
        self.path.write_text(f"f\t{EXCEPTION}\n", encoding="utf-8")
        seen: list[str] = []

        def compile_s(cand, src, flags, out, mode="-S"):
            seen.append(flags)
            return False, "parado"

        def run(*extra):
            seen.clear()
            argv = ["--source", "x.c", "--start", "0", "--end", "8", "--elf", "x", "--workdir", str(self.root / "w")]
            with mock.patch.object(probe, "flags_for", lambda name: probe.load_function_flags(self.path)
                                   .get(name, probe.PINNED_FLAGS)), \
                 mock.patch.object(probe, "reference_bytes", lambda *a: bytes(8)), \
                 mock.patch.object(probe, "candidates", lambda *a: [{"id": "fake", "assembler": "as"}]), \
                 mock.patch.object(probe, "compile_s", compile_s), \
                 contextlib.redirect_stdout(io.StringIO()):
                probe.main(argv + list(extra))
            return list(seen)

        self.assertEqual(run("--function", "f"), [EXCEPTION])
        self.assertEqual(run("--function", "g"), [probe.PINNED_FLAGS, EXCEPTION])  # não casou: plano B
        self.assertEqual(run("--function", "g", "--no-fallback"), [probe.PINNED_FLAGS])
        self.assertEqual(run("--function", "f", "--flags", "-O1 -G0"), ["-O1 -G0"])  # explícito vence

    def test_permuter_compile_forwards_flags(self):
        seen: list[str] = []

        def compile_s(cand, src, flags, out, mode="-S"):
            seen.append(flags)
            return False, "parado"

        with mock.patch.object(permuter_compile, "pinned_candidate", lambda c: {}), \
             mock.patch.object(permuter_compile.probe, "compile_s", compile_s), \
             contextlib.redirect_stderr(io.StringIO()):
            permuter_compile.main(["x.c", "-o", str(self.root / "o.o")])
            permuter_compile.main(["x.c", "-o", str(self.root / "o.o"), f"--flags={EXCEPTION}"])
        self.assertEqual(seen, [probe.PINNED_FLAGS, EXCEPTION])


if __name__ == "__main__":
    unittest.main()
