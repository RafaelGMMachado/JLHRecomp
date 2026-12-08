"""Tabelas do lote 20261207-144320-001-fase8-001abf78 (não lê o ELF de referência)."""
import re
import unittest
from pathlib import Path

from tests.asm_support import ensure_asm as setUpModule  # noqa: F401

ROOT = Path(__file__).resolve().parents[1]
BATCH = "20261207-144320-001-fase8-001abf78"
START, END = 0x001ABF78, 0x001CD518


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return [line.split("\t") for line in lines if line and not line.startswith("#")]


def batch_c_rows():
    return [r for r in table("decomp/src/functions.tsv") if START <= int(r[1], 16) < END]


class Batch001abf78Tables(unittest.TestCase):
    def test_c_sources_are_plain_c(self):
        rows = batch_c_rows()
        self.assertTrue(rows)
        for row in rows:
            with self.subTest(name=row[0]):
                source = (ROOT / "decomp/src" / row[3]).read_text(encoding="utf-8")
                for statement in re.findall(r'\basm\s*\(\s*"([^"]*)"', source):
                    self.assertRegex(statement, r"^\.(extern|set)\b")
                self.assertNotIn("__asm__", source)
                self.assertNotIn("#include", source)

    def test_skipped_are_not_in_c(self):
        names = {r[0] for r in table("decomp/src/functions.tsv")}
        for row in table("docs/matching/skipped.tsv"):
            if row[1] == BATCH:
                with self.subTest(name=row[0]):
                    self.assertNotIn(row[0], names)
                    self.assertTrue(row[2].strip())

    def test_no_c_or_near_function_shifts_the_image(self):
        # Com laço, o cc1 emite .p2align 3 e o objeto C é completado até múltiplo
        # de 8. Com fim desalinhado e um trecho dead_code 4 bytes depois, a imagem
        # inteira se desloca. Vale também para near/, que o permuter pode promover.
        dead = {int(r[0], 16) for r in table("docs/census/dead_code.tsv")}
        asm = (ROOT / "decomp/asm/cod/000000.s").read_text(encoding="utf-8")
        sources = {r[0]: ROOT / "decomp/src" / r[3] for r in batch_c_rows()}
        ends = {r[0]: int(r[2], 16) for r in batch_c_rows()}
        for path in (ROOT / "docs/matching/near").glob("*.c"):
            address = re.fullmatch(r"(?:FUN|func)_([0-9A-Fa-f]{8})", path.stem)
            if address and START <= int(address[1], 16) < END:
                size = re.search(r"(?m)^nonmatching %s, (0x[0-9A-Fa-f]+)" % path.stem, asm)
                self.assertIsNotNone(size, path.stem)
                ends[path.stem] = int(address[1], 16) + int(size[1], 16)
                sources[path.stem] = path
        loop = re.compile(r"\bfor\s*\(|\bgoto\b|\bwhile\s*\((?!\s*0\s*\))")
        for name, end in ends.items():
            if loop.search(sources[name].read_text(encoding="utf-8")):
                with self.subTest(name=name):
                    self.assertFalse(end % 8 == 4 and end + 4 in dead)


if __name__ == "__main__":
    unittest.main()
