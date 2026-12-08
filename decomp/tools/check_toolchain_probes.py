"""Phase 4 gate: every probe in decomp/toolchain/probes.tsv must rebuild byte for byte with the pinned toolchain.

Pinned toolchain: SN Systems ProDG ee-gcc 2.95.3-136 (cc1), probe_compile.PINNED_FLAGS, SN ps2eeas 1.8.19 with the
short-loop rule (loops shorter than 6 instructions padded with nops before the branch) emulated by
decomp/tools/probe_compile.py. Compilers are external (default: <tools root>/compilers, see tool_paths.py); the
reference ELF stays under local-data/ (read-only).
"""
from __future__ import annotations

import argparse
import importlib.util
import os
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tool_paths  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
_spec = importlib.util.spec_from_file_location("probe_compile", ROOT / "decomp" / "tools" / "probe_compile.py")
probe = importlib.util.module_from_spec(_spec)
assert _spec and _spec.loader
sys.modules[_spec.name] = probe
_spec.loader.exec_module(probe)

PINNED = probe.PINNED_COMPILER
FLAGS = probe.PINNED_FLAGS


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    main_repo = Path(os.environ.get("ORQ_MAIN_REPO") or ROOT)
    ap.add_argument("--elf", type=Path, default=main_repo / "local-data" / "target" / "SLUS_213.04")
    ap.add_argument("--compilers", default=str(tool_paths.compilers_dir()))
    ap.add_argument("--all", action="store_true", help="test every candidate and flag set, not only the pinned one")
    a = ap.parse_args()
    rows = [ln.split("\t") for ln in (ROOT / "decomp" / "toolchain" / "probes.tsv").read_text(encoding="utf-8").splitlines()
            if ln.strip() and not ln.startswith("#")]
    failed = 0
    with tempfile.TemporaryDirectory() as tmp:
        for name, start, end, lang in rows:
            src = ROOT / "decomp" / "toolchain" / "probes" / f"{name}.{'cpp' if lang.strip() == 'cpp' else 'c'}"
            cmd = [sys.executable, str(ROOT / "decomp" / "tools" / "probe_compile.py"), "--source", str(src), "--function", name,
                   "--start", start, "--end", end, "--elf", str(a.elf), "--compilers", a.compilers,
                   "--workdir", str(Path(tmp) / name)]
            if not a.all:
                cmd += ["--only", PINNED, "--flags", FLAGS]
            p = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
            print(f"{name}: {'OK' if p.returncode == 0 else 'FALHOU'}")
            if p.returncode != 0 or a.all:
                print(p.stdout[-3000:])
            failed += p.returncode != 0
    print(f"{len(rows) - failed} / {len(rows)} probes byte-identical with {PINNED} {FLAGS}")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
