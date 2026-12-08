"""tools/setup.py (preparação a partir da cópia do jogo), pós-processamento do splat, caminhos e clone limpo.

Nada aqui usa dados do jogo: a ISO e o ELF são sintéticos, com os SHA-256 esperados trocados.
"""
from __future__ import annotations

import hashlib
import io
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
for sub in ("tools", "decomp/tools"):
    sys.path.insert(0, str(ROOT / sub))

import check_fresh_clone  # noqa: E402
import setup  # noqa: E402
import splat_postprocess as pp  # noqa: E402
import tool_paths  # noqa: E402

SECTOR = 2048
FAKE_ELF = b"\x7fELF synthetic boot file"
FAKE_ELF_SHA = hashlib.sha256(FAKE_ELF).hexdigest()


def directory_record(name: bytes, lba: int, size: int, flags: int = 0) -> bytes:
    length = 33 + len(name) + (1 - len(name) % 2)
    record = bytearray(length)
    record[0] = length
    struct.pack_into("<I", record, 2, lba)
    struct.pack_into("<I", record, 10, size)
    record[25] = flags
    record[32] = len(name)
    record[33 : 33 + len(name)] = name
    return bytes(record)


def fake_iso(elf: bytes) -> bytes:
    cnf = b"BOOT2 = cdrom0:\\SLUS_213.04;1\r\n"
    root = (directory_record(b"SYSTEM.CNF;1", 19, len(cnf)) + directory_record(b"SLUS_213.04;1", 20, len(elf)))
    image = bytearray(21 * SECTOR)
    pvd = bytearray(SECTOR)
    pvd[0], pvd[1:6], pvd[6] = 1, b"CD001", 1
    record = directory_record(b"\x00", 18, SECTOR, 2)
    pvd[156 : 156 + len(record)] = record
    image[16 * SECTOR : 17 * SECTOR] = pvd
    for lba, data in ((18, root), (19, cnf), (20, elf)):
        image[lba * SECTOR : lba * SECTOR + len(data)] = data
    return bytes(image)


class Sandbox(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp, ignore_errors=True)
        env = mock.patch.dict(os.environ)
        env.start()
        self.addCleanup(env.stop)
        for name in ("ORQ_MAIN_REPO", "JLH_TOOLS", "JLH_SPLAT_PYTHON"):
            os.environ.pop(name, None)

    def write(self, name: str, data: bytes) -> Path:
        path = self.tmp / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        return path


class SourceTests(Sandbox):
    def test_wrong_elf_is_rejected_with_a_clear_message(self):
        bad = self.write("other.elf", b"another region")
        with self.assertRaises(setup.SetupError) as error:
            setup.elf_from_file(bad)
        self.assertIn("região/versão errada", str(error.exception))
        self.assertIn(setup.EXPECTED_ELF_SHA256, str(error.exception))

    def test_wrong_iso_is_rejected_before_extraction(self):
        iso = self.write("other.iso", fake_iso(FAKE_ELF))
        with self.assertRaises(setup.SetupError) as error, redirect_stdout(io.StringIO()):
            setup.elf_from_iso(iso)
        self.assertIn(setup.EXPECTED_ISO_SHA256, str(error.exception))

    def test_boot_elf_is_read_from_the_iso(self):
        image = fake_iso(FAKE_ELF)
        iso = self.write("game.iso", image)
        with mock.patch.object(setup, "EXPECTED_ISO_SHA256", hashlib.sha256(image).hexdigest()), \
                mock.patch.object(setup, "EXPECTED_ELF_SHA256", FAKE_ELF_SHA), redirect_stdout(io.StringIO()):
            self.assertEqual(setup.elf_from_iso(iso), FAKE_ELF)

    def test_main_reports_failure_with_exit_code_2(self):
        errors = io.StringIO()
        with redirect_stderr(errors):
            code = setup.main(["--check", "--elf", str(self.tmp / "missing")])
        self.assertEqual(code, 2)
        self.assertIn("ELF não encontrado", errors.getvalue())

    def test_no_source_configured(self):
        with self.assertRaises(setup.SetupError) as error:
            setup.find_elf(self.tmp, None, None)
        self.assertIn("--iso", str(error.exception))


class RunTests(Sandbox):
    """Fluxo do comando com a geração substituída: idempotência, --check, --ensure e configuração local."""

    def setUp(self):
        super().setUp()
        self.calls = 0

        def generate(root, elf, python):
            self.calls += 1
            digests = {}
            for name in setup.OUTPUTS:
                setup.write_atomic(root / name, b"generated\n")
                digests[name] = hashlib.sha256(b"generated\n").hexdigest()
            setup.write_atomic(root / setup.MANIFEST,
                               setup.json.dumps({"key": setup.input_key(root), "outputs": digests}).encode())

        for name, value in (("EXPECTED_ELF_SHA256", FAKE_ELF_SHA), ("generate", generate),
                            ("splat_python", lambda root, explicit: "python"), ("warn_missing_tools", lambda root: None)):
            patcher = mock.patch.object(setup, name, value)
            patcher.start()
            self.addCleanup(patcher.stop)
        self.repo = self.tmp / "repo"
        self.elf = self.write("copy/SLUS_213.04", FAKE_ELF)

    def run_setup(self, *argv: str) -> tuple[int, str]:
        out = io.StringIO()
        with redirect_stdout(out):
            code = setup.run(setup.parser().parse_args(list(argv)), self.repo)
        return code, out.getvalue()

    def test_idempotent_check_and_saved_choice(self):
        self.assertEqual(self.run_setup("--elf", str(self.elf))[0], 0)
        self.assertEqual((self.repo / setup.TARGET).read_bytes(), FAKE_ELF)
        self.assertEqual(tool_paths.read_config(self.repo)["elf"], str(self.elf))
        self.assertEqual(self.run_setup()[0], 0)
        self.assertEqual(self.calls, 1)
        self.assertEqual(self.run_setup("--check")[0], 0)

        # O caminho guardado basta se a cópia local sumir.
        (self.repo / setup.TARGET).unlink()
        self.assertEqual(self.run_setup()[0], 0)
        self.assertTrue((self.repo / setup.TARGET).is_file())

    def test_check_reports_and_does_not_write(self):
        code, out = self.run_setup("--check", "--elf", str(self.elf))
        self.assertEqual(code, 1)
        self.assertIn("ausente: decomp/asm/cod/000000.s", out)
        self.assertFalse(self.repo.exists())

    def test_ensure_keeps_hand_edits_and_plain_run_restores(self):
        self.run_setup("--elf", str(self.elf))
        edited = self.repo / setup.TEXT_OUTPUT
        edited.write_bytes(b"experiment\n")
        self.assertEqual(self.run_setup("--check")[0], 1)
        code, out = self.run_setup("--ensure")
        self.assertEqual((code, self.calls, edited.read_bytes()), (0, 1, b"experiment\n"))
        self.assertIn("Aviso", out)
        self.run_setup()
        self.assertEqual((self.calls, edited.read_bytes()), (2, b"generated\n"))

    def test_changed_input_or_missing_output_regenerates_on_ensure(self):
        self.run_setup("--elf", str(self.elf))
        (self.repo / setup.VU_OUTPUT).unlink()
        self.run_setup("--ensure")
        self.assertEqual(self.calls, 2)
        self.write("repo/decomp/config/function_starts.txt", b"0x00100000\n")
        self.run_setup("--ensure")
        self.assertEqual(self.calls, 3)

    def test_line_endings_do_not_make_inputs_stale(self):
        self.write("repo/decomp/config/function_starts.txt", b"0x00100000\n")
        key = setup.input_key(self.repo)
        self.write("repo/decomp/config/function_starts.txt", b"0x00100000\r\n")
        self.assertEqual(setup.input_key(self.repo), key)


class PostprocessTests(unittest.TestCase):
    SPLAT = "\n".join([
        "nonmatching FUN_00100000, 0x4", "", "glabel FUN_00100000",
        "    /* 0 00100000 0800E003 */  jr         $ra", "endlabel FUN_00100000", "",
        "nonmatching func_00100008, 0x4", "", "glabel func_00100008",
        "    /* 8 00100008 1000BD27 */  addiu      $sp, $sp, 0x10", "endlabel func_00100008",
        "    /* C 0010000C 000082A3 */  sb         $v0, %gp_rel(D_X)($gp)", ""])

    def test_dead_code_becomes_words_without_labels(self):
        out = pp.text_words(self.SPLAT, [(0x100008, 0x100010)])
        self.assertIn("glabel FUN_00100000", out)
        self.assertNotIn("func_00100008", out)
        self.assertIn("    .word 0x27BD0010  # 8 00100008 1000BD27 addiu $sp, $sp, 0x10", out)
        self.assertIn("%gp_rel(D_X)", out)  # operando simbólico continua instrução

    def test_range_without_instruction_is_an_error(self):
        with self.assertRaises(ValueError):
            pp.text_words(self.SPLAT, [(0x200000, 0x200004)])

    def test_only_hinted_functions_stay_literal_in_data(self):
        text = ".word func_00100008\n.word func_00100020\n"
        self.assertEqual(pp.keep_data_literals(text, [0x100008]), ".word 0x00100008\n.word func_00100020\n")

    def test_repository_lists_are_consistent_with_dead_code(self):
        ranges = pp.load_ranges(ROOT / "decomp/config/text_word_ranges.txt")
        for line in (ROOT / "docs/census/dead_code.tsv").read_text(encoding="utf-8").splitlines():
            if line.startswith("0x"):
                start, size = line.split("\t")[:2]
                low, high = int(start, 16), int(start, 16) + int(size, 0)
                self.assertTrue(any(a <= low and high <= b for a, b in ranges),
                                f"{start}: sem faixa em text_word_ranges.txt")


class ToolPathTests(Sandbox):
    def test_resolution_order(self):
        repo = self.tmp / "repo"
        self.assertEqual(tool_paths.tools_root(repo), Path(repo.anchor) / "Tools" / "JusticeLeagueHeroes")
        main = self.tmp / "main"
        self.write("main/local-data/setup.json", b'{"tools_root": "from-main"}')
        os.environ["ORQ_MAIN_REPO"] = str(main)
        self.assertEqual(tool_paths.tools_root(repo), Path("from-main"))
        self.write("repo/local-data/setup.json", b'{"tools_root": "from-config"}')
        self.assertEqual(tool_paths.tools_root(repo), Path("from-config"))
        os.environ["JLH_TOOLS"] = "from-env"
        self.assertEqual(tool_paths.tools_root(repo), Path("from-env"))


class SnapshotTests(Sandbox):
    def test_snapshot_leaves_out_ignored_files_even_if_still_tracked(self):
        def git(*args):
            subprocess.run(["git", *args], cwd=self.tmp, check=True, capture_output=True)

        git("init", "--quiet")
        self.write("decomp/asm/cod/000000.s", b"nop\n")
        self.write("kept.txt", b"x\n")
        self.write("removed.txt", b"x\n")
        git("add", "--all")
        self.write(".gitignore", b"/decomp/asm/**/*.s\n")
        self.write("new.txt", b"x\n")
        (self.tmp / "removed.txt").unlink()
        self.assertEqual(check_fresh_clone.snapshot_files(self.tmp), [".gitignore", "kept.txt", "new.txt"])


if __name__ == "__main__":
    unittest.main()
