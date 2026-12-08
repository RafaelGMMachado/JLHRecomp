from __future__ import annotations

import tempfile
import unittest
from pathlib import Path
from unittest import mock

from decomp.tools import probe_compile


class WslLookupTests(unittest.TestCase):
    """O WSL só é consultado quando um compilador Sony (binário Linux) pode ser escolhido."""

    def test_sn_only_does_not_query_wsl(self) -> None:
        with tempfile.TemporaryDirectory() as tmp, \
                mock.patch.object(probe_compile, "wsl_ready", side_effect=AssertionError("consultou o WSL")):
            probe_compile.candidates(Path(tmp), ["sn-2.95.3-136+loop6"])

    def test_sony_or_unfiltered_queries_wsl(self) -> None:
        for wanted in (["sony-2.96"], []):
            with tempfile.TemporaryDirectory() as tmp, \
                    mock.patch.object(probe_compile, "wsl_ready", return_value=False) as ready:
                probe_compile.candidates(Path(tmp), wanted)
                ready.assert_called_once()


class WslCompileTests(unittest.TestCase):
    """Entrada e saída passam por /tmp do WSL, numa única chamada."""

    def test_copies_to_tmp_and_back_in_one_call(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            src, out = Path(tmp, "f.c"), Path(tmp, "f.s")
            src.write_text("", encoding="utf-8")

            def run(cmd, **_kwargs):
                out.write_text("ok", encoding="utf-8")
                return mock.Mock(returncode=0, stdout="", stderr="")

            cand = {"kind": "wsl", "driver": str(Path(tmp, "ee-gcc"))}
            with mock.patch.object(probe_compile.subprocess, "run", side_effect=run) as spy:
                self.assertEqual(probe_compile.compile_s(cand, src, "-O2 -G0", out), (True, ""))
            spy.assert_called_once()
            cmd = spy.call_args.args[0]
            self.assertEqual(cmd[:4], ["wsl", "--", "bash", "-c"])
            self.assertIn("mktemp -d /tmp/", cmd[4])
            self.assertIn('"$d/src/"f.c -o "$d/out"', cmd[4])
            self.assertIn('cp "$d/out" ', cmd[4])


if __name__ == "__main__":
    unittest.main()
