"""Firewall da ROM: aprova o índice do projeto e reprova fixtures plantadas num repositório temporário.

As fixtures são montadas em tempo de execução para este arquivo não ser reprovado por elas.
"""

import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
AUDIT = ROOT / "tools" / "audit_rom_firewall.py"
POLICY = ROOT / "tools" / "rom_firewall.json"


def audit(*args: str) -> subprocess.CompletedProcess:
    return subprocess.run([sys.executable, str(AUDIT), *args], cwd=ROOT, capture_output=True, text=True)


class RomFirewallDefaultPolicy(unittest.TestCase):
    def test_default_policy_audits_the_index(self):
        proc = audit()
        self.assertEqual(proc.returncode, 0, proc.stdout + proc.stderr)


class RomFirewallPlantedFixtures(unittest.TestCase):
    def setUp(self):
        self.repo = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.repo, ignore_errors=True)
        subprocess.run(["git", "init", "--quiet"], cwd=self.repo, check=True)

    def plant(self, name: str, text: str) -> subprocess.CompletedProcess:
        path = self.repo / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        subprocess.run(["git", "add", "--force", "--", name], cwd=self.repo, check=True, capture_output=True)
        return audit("--root", str(self.repo), "--policy", str(POLICY))

    def assert_rejected(self, proc: subprocess.CompletedProcess, reason: str):
        self.assertEqual(proc.returncode, 1, proc.stdout + proc.stderr)
        self.assertIn(reason, proc.stdout)

    def test_clean_files_pass(self):
        short = "".join(f"    .word 0x{i:08X}\n" for i in range(8))
        proc = self.plant("notes.md", "exemplo `E:" + "\\` e cdrom0:\\GAME e C:\\Program Files\\Git\n" + short)
        self.assertEqual(proc.returncode, 0, proc.stdout + proc.stderr)
        proc = self.plant("decomp/asm/ee/entry.ld", "SECTIONS { KEEP(*(.text.code_00100000)) }\n")
        self.assertEqual(proc.returncode, 0, proc.stdout + proc.stderr)

    def test_any_assembly_under_decomp_asm(self):
        self.assert_rejected(self.plant("decomp/asm/cod/000000.s", "nop\n"), "generated game assembly")

    def test_long_word_block_elsewhere(self):
        block = "".join(f"    .word 0x{i:08X}\n\n" for i in range(40))
        self.assert_rejected(self.plant("docs/dump.txt", block), "game data dump")

    def test_long_byte_block(self):
        self.assert_rejected(self.plant("tools/x.inc", "    .byte 0x01, 0x02\n" * 40), "game data dump")

    def test_disassembly_listing(self):
        lines = "".join(f"    /* {i:X} {0x100000 + 4 * i:08X} 00000000 */  nop\n" for i in range(40))
        self.assert_rejected(self.plant("docs/listing.md", lines), "game disassembly")

    def test_machine_paths(self):
        paths = ["E:" + "\\Tools\\x", "D:" + "/Emulation/roms", "C:" + "\\Users\\someone\\x", "E:" + "\\\\Tools",
                 "C:" + "/Users/someone", "/mnt/" + "e/Tools"]
        for index, value in enumerate(paths):
            with self.subTest(value=value):
                self.assert_rejected(self.plant(f"p{index}.md", f"caminho: {value}\n"), "machine-specific")


if __name__ == "__main__":
    unittest.main()
