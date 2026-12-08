"""O asm do jogo não é versionado: gera-o (uma vez) para os testes que o leem."""
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def ensure_asm() -> None:
    """Roda `tools/setup.py --ensure`; sem a cópia do jogo ou o splat, o módulo de teste é pulado."""
    proc = subprocess.run([sys.executable, str(ROOT / "tools" / "setup.py"), "--ensure"], cwd=ROOT,
                          capture_output=True, text=True, errors="replace")
    if proc.returncode:
        lines = (proc.stderr or proc.stdout).strip().splitlines()
        raise unittest.SkipTest("asm do jogo indisponível (docs/SETUP.md): " + (lines[0] if lines else "falha"))
