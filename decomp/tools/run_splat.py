"""Run the pinned splat CLI while keeping VU microcode opaque.

splat 0.50.1 treats every `hasm` segment as EE instructions during its scan.
The game's .vutext is VU microcode represented as opaque words, so scanning it
as R5900 code invents bogus functions and references. Keep the normal hasm
behavior everywhere else and skip only the configured 0x29FFE0 VU segment.
"""
from __future__ import annotations

import sys

from splat.segtypes.common.hasm import CommonSegHasm


_scan = CommonSegHasm.scan


def _scan_without_vutext(self, rom_bytes):
    if self.rom_start == 0x29FFE0 and self.rom_end == 0x2A4D00:
        return
    return _scan(self, rom_bytes)


CommonSegHasm.scan = _scan_without_vutext

from splat.__main__ import splat_main  # noqa: E402

if __name__ == "__main__":
    splat_main()
