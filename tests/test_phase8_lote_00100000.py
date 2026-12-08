"""Lote 20261207-031139-001 da Fase 8: 0x00100000..0x00112f30, funções de jogo até 0x80 bytes.

Não lê o ELF de referência: compara com o asm do splat (decomp/tools/diff_function.py).
Aceita que um candidato pulado seja casado depois (sai de skipped.tsv e entra em functions.tsv).
"""
import subprocess
import sys
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from tests.asm_support import ensure_asm as setUpModule  # noqa: F401

from decomp.tools import tool_paths

ROOT = Path(__file__).resolve().parents[1]
COMPILERS = tool_paths.compilers_dir()
CANDIDATES = """
FUN_00100560 FUN_001005c0 FUN_00100788 FUN_001007e0 FUN_00100858 FUN_00100a78 func_00100D80
func_00100F38 func_00101540 FUN_00101620 FUN_001016f8 FUN_00101880 FUN_00101a50 FUN_00101ae0
FUN_00101b28 FUN_00102170 FUN_00102220 FUN_001023c0 FUN_00102420 FUN_00102bb0 func_00102C28
func_00102ED0 FUN_001030c0 FUN_001034f0 FUN_001035b0 func_001036D8 FUN_00103828 FUN_001038a8
FUN_00103ae8 FUN_00103c00 FUN_00103c80 FUN_001049e0 FUN_00104d68 FUN_00104db8 FUN_00104e10
FUN_00106570 FUN_001068b8 FUN_00106dc0 FUN_00106ee0 FUN_00107290 FUN_00108510 FUN_00108588
FUN_00108610 FUN_001087f8 FUN_00108a68 FUN_001095f0 FUN_00109bb8 FUN_00109c30 FUN_00109dc0
FUN_0010c100 FUN_0010ec78 FUN_00110da8 FUN_001111e0 FUN_00111798 FUN_00112d00 FUN_00112e40
FUN_00112ed8
""".split()


def table(path: Path) -> dict[str, list[str]]:
    out = {}
    for line in path.read_text(encoding="utf-8-sig").splitlines():
        if line.strip() and not line.startswith("#"):
            cols = line.split("\t")
            out[cols[0]] = cols[1:]
    return out


class Batch00100000(unittest.TestCase):
    def setUp(self):
        self.c = table(ROOT / "decomp/src/functions.tsv")
        self.skipped = table(ROOT / "docs/matching/skipped.tsv")

    def test_every_candidate_is_in_c_or_skipped_with_reason(self):
        self.assertEqual(len(CANDIDATES), 57)
        for name in CANDIDATES:
            with self.subTest(name=name):
                self.assertNotEqual(name in self.c, name in self.skipped)
                if name in self.skipped:
                    self.assertTrue(self.skipped[name][1].strip())
        self.assertGreaterEqual(sum(n in self.c for n in CANDIDATES), 42)

    @unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixada ausente")
    def test_matched_sources_reproduce_splat_words(self):
        def diff(name):
            run = subprocess.run(
                [sys.executable, str(ROOT / "decomp/tools/diff_function.py"), name, str(ROOT / "decomp/src" / f"{name}.c"),
                 "--workdir", str(ROOT / "local-data/build/test-lote-00100000")],
                cwd=ROOT, capture_output=True)
            return name, run.returncode

        with ThreadPoolExecutor(8) as pool:
            failed = [n for n, rc in pool.map(diff, [n for n in CANDIDATES if n in self.c]) if rc]
        self.assertEqual(failed, [])


class SectionPadding(unittest.TestCase):
    def test_001034f0_has_no_aligned_loop(self):
        # 0x74 bytes: um laço for/while geraria .p2align 3 e a seção sairia com 4 bytes a mais.
        source = (ROOT / "decomp/src/FUN_001034f0.c").read_text(encoding="utf-8")
        self.assertIn("goto again", source)


if __name__ == "__main__":
    unittest.main()
