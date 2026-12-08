#!/usr/bin/env python3
"""Prepare the ordered splat linker script and patch its ELF container."""
from __future__ import annotations

import argparse
import json
import re
import struct
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
INPUT_RE = re.compile(r"^\s*KEEP\(\*\((\.(?:text|data|rodata|gcc_except_table|sdata|sbss|bss)\.[^)]+)\)\)\s*$")


def linker_script(shift: str | None, output: Path, sectioned_text: Path, sectioned_data: Path, shift_bytes: int = 16,
                  shift_at: int | None = None) -> None:
    splat = (ROOT / "decomp/config/linker/SLUS_213.04.ld").read_text(encoding="utf-8")
    old = (ROOT / "decomp/asm/ee/entry.ld").read_text(encoding="utf-8")
    names: dict[str, list[str]] = {k: [] for k in ("text", "data", "rodata", "gcc_except_table", "sdata", "sbss", "bss")}
    for line in old.splitlines():
        match = INPUT_RE.match(line.strip())
        if match:
            section = match.group(1)
            cat = section[1:].split(".", 1)[0]
            if section not in names[cat]:
                names[cat].append(section)

    # The code is split into per-function input sections by macro.inc. Expand
    # the broad splat wildcard so the insertion can be placed at one function.
    def address_of_section(section: str) -> int:
        match = re.search(r"_([0-9a-fA-F]{8})$", section)
        return int(match.group(1), 16) if match else 0xFFFFFFFF

    text_sections = []
    text_alignments: dict[str, int] = {}
    c_objects: dict[str, str] = {}
    for line in sectioned_text.read_text(encoding="utf-8").splitlines():
        c_match = re.match(r"\s*# C_OBJECT (\.text\.[^ ]+) (\S+)", line)
        if c_match:
            c_objects[c_match.group(1)] = c_match.group(2)
        match = re.match(r"\s*\.section\s+(\.text\.[^,\s]+)", line)
        if match and match.group(1) not in text_sections:
            text_sections.append(match.group(1))
        align_match = re.match(r"\s*# RELOC_ALIGN (\.text\.[^ ]+) (\d+)", line)
        if align_match:
            text_alignments[align_match.group(1)] = int(align_match.group(2))
    text_sections = [s for s in text_sections if s.startswith(".text.")]
    text_sections.sort(key=address_of_section)
    if not text_sections:
        raise SystemExit("entry.ld contains no ordered .text input sections")
    text_functions = [s for s in text_sections if s.startswith(".text.code_")]
    if not text_functions:
        raise SystemExit("sectionized text has no function sections")
    # "text" inserts in the middle of .text; "textstart" right after the first
    # function, so every literal reference to code (vtables, callback tables)
    # has to move and the shift gate can see it.
    text_mid = text_functions[0] if shift == "textstart" else text_functions[len(text_functions) // 2]
    # The 16 bytes go AFTER the chosen section: the original insertion address
    # is the start of the section that follows it.
    shift_address = (address_of_section(text_sections[text_sections.index(text_mid) + 1])
                     if shift in ("text", "textstart") else None)
    data_source = ROOT / "decomp/asm/data/cod/2A4D00.data.s"
    data_sections = []
    data_alignments: dict[str, int] = {}
    sectioned_data_path = Path(sectioned_data)
    for line in sectioned_data_path.read_text(encoding="utf-8").splitlines():
        align_match = re.match(r"\s*# RELOC_ALIGN (\.data\.[^ ]+) (\d+)", line)
        if align_match:
            data_alignments[align_match.group(1)] = int(align_match.group(2))
        section_match = re.match(r"\s*\.section\s+(\.data\.d_[^,\s]+)", line)
        if section_match and section_match.group(1) not in data_sections:
            data_sections.append(section_match.group(1))
    for line in data_source.read_text(encoding="utf-8").splitlines():
        match = re.match(r"\s*nonmatching\s+D_([0-9a-fA-F]{8})\b", line)
        if match:
            section = f".data.d_{match.group(1).lower()}"
            if section not in data_sections:
                data_sections.append(section)
    data_sections.sort(key=address_of_section)
    if not data_sections:
        raise SystemExit("entry.ld contains no ordered .data input sections")
    data_mid = data_sections[len(data_sections) // 2]
    if shift == "data" and shift_at is not None:
        # Diagnostic placement: insert before the first .data object at or after shift_at.
        later = [i for i, sec in enumerate(data_sections) if i > 0 and address_of_section(sec) >= shift_at]
        if not later:
            raise SystemExit(f"no .data object starts at or after 0x{shift_at:08X}")
        data_mid = data_sections[later[0] - 1]
    if shift == "data":
        shift_address = address_of_section(data_sections[data_sections.index(data_mid) + 1])
    elif shift == "vutext":
        shift_address = 0x0039FFE0
    elif shift == "bss" and shift_at is not None:
        # Diagnostic: the padding is inserted inside the .bss source (pad-bss); the
        # undefined bss aliases at or after the first moved object follow it.
        shift_address = first_bss_object_at(shift_at)

    def selectors(obj: str, sections: list[str], aligns: dict[str, int] | None = None) -> str:
        lines: list[str] = []
        for section in sections:
            if aligns and section in aligns:
                lines.append(f"        . = ALIGN(., {1 << aligns[section]});")
            lines.append(f"        {obj}({section});")
        return "\n".join(lines)

    def replace_once(source: str, old_line: str, replacement: str) -> str:
        if source.count(old_line) != 1:
            raise SystemExit(f"linker template line count is not one: {old_line}")
        return source.replace(old_line, replacement, 1)

    text_selectors: list[str] = []
    for section in text_sections:
        if section in text_alignments:
            text_selectors.append(f"        . = ALIGN(., {1 << text_alignments[section]});")
        text_selectors.append(f"        {c_objects.get(section, 'build/asm/cod/000000.o')}({section});")
    splat = replace_once(splat, "        build/asm/cod/000000.o(.text*);", "\n".join(text_selectors))
    splat = replace_once(splat, "        build/asm/data/cod/2A4D00.data.o(.data*);", selectors("build/asm/data/cod/2A4D00.data.o", data_sections, data_alignments))
    splat = replace_once(splat, "        build/asm/data/cod/2C8200.rodata.o(.rodata*);", "        build/asm/data/cod/2C8200.rodata.o(.rodata);")

    # Preserve the target's linker alignment gaps while keeping section sizes
    # equal to their actual content. The two 0x50-byte bss gaps and the 0xA4
    # trailing zero range are represented as linker padding, not source bytes.
    splat = replace_once(
        splat,
        "        . = ALIGN(., 16);\n        cod_SDATA_END = .;",
        "        cod_SDATA_END = .;",
    )
    for section in ("DATA", "RODATA", "GCC_EXCEPT_TABLE"):
        splat = replace_once(
            splat,
            f"        . = ALIGN(., 16);\n        cod_{section}_END = .;",
            f"        cod_{section}_END = .;",
        )
    splat = replace_once(splat, "    .cod_bss (NOLOAD) :", "    .cod_bss ALIGN(cod_SDATA_END, 16) + 0x50 (NOLOAD) :")
    splat = replace_once(
        splat,
        "        . = ALIGN(., 16);\n        cod_SBSS_END = .;\n        cod_SBSS_SIZE = ABSOLUTE(cod_SBSS_END - cod_SBSS_START);\n        cod_BSS_START = .;",
        "        cod_SBSS_END = .;\n        cod_SBSS_SIZE = ABSOLUTE(cod_SBSS_END - cod_SBSS_START);\n        . = ALIGN(., 16);\n        . += 0x50;\n        cod_BSS_START = .;",
    )
    splat = replace_once(
        splat,
        "        . = ALIGN(., 16);\n        cod_BSS_END = .;",
        "        . = ALIGN(., 16);\n        . += 0xA4;\n        cod_BSS_END = .;",
    )
    splat = replace_once(splat, "    cod_VRAM_END = .;", "    cod_VRAM_END = cod_BSS_END;")

    # In the splat script these markers surround the individual text/data
    # inputs. The linker symbol records the original address of the insertion.
    if shift in ("text", "textstart"):
        line = f"        build/asm/cod/000000.o({text_mid});"
        splat = replace_once(splat, line, line + f"\n        __shift_at = .;\n        . += 0x{shift_bytes:X};")
    # Keep VU instructions separate from the trailing 0x50-byte data padding.
    text_tail = "        . = ALIGN(., 16);\n        cod_TEXT_END = .;\n        cod_TEXT_SIZE = ABSOLUTE(cod_TEXT_END - cod_TEXT_START);"
    if splat.count(text_tail) != 1:
        raise SystemExit("cannot locate the text end markers in splat linker template")
    splat = splat.replace(text_tail, "        cod_TEXT_END = .;\n        cod_TEXT_SIZE = ABSOLUTE(cod_TEXT_END - cod_TEXT_START);\n        build/asm/cod/000000.o(.text_pad);", 1)
    marker = "        cod_DATA_START = .;"
    if splat.count(marker) != 1:
        raise SystemExit("cannot locate the data start marker in splat linker template")
    vu = ["        cod_VUTEXT_START = .;"]
    if shift == "vutext":
        vu += ["        __shift_at = .;", f"        . += 0x{shift_bytes:X};"]
    vu += [
        "        build/asm/cod/29FFE0.o(.vutext);",
        "        cod_VUTEXT_END = .;",
        "        build/asm/cod/29FFE0.o(.vutext_pad);",
        "        cod_DATA_START = .;",
    ]
    splat = replace_once(splat, marker, "\n".join(vu))
    # The last 0x30 bytes in the splat data stream and the 0x70 bytes before
    # the exception table are loadable padding outside their ELF sections.
    splat = replace_once(
        splat,
        "        cod_DATA_SIZE = ABSOLUTE(cod_DATA_END - cod_DATA_START);",
        "        cod_DATA_SIZE = ABSOLUTE(cod_DATA_END - cod_DATA_START);\n        build/asm/data/cod/2A4D00.data.o(.data_pad);",
    )
    splat = replace_once(
        splat,
        "        cod_RODATA_SIZE = ABSOLUTE(cod_RODATA_END - cod_RODATA_START);",
        "        cod_RODATA_SIZE = ABSOLUTE(cod_RODATA_END - cod_RODATA_START);\n        build/asm/data/cod/2C8200.rodata.o(.rodata_pad);",
    )
    splat = replace_once(
        splat,
        "        cod_GCC_EXCEPT_TABLE_START = .;\n        build/asm/cod/000000.o(.gcc_except_table*);\n        build/asm/cod/29FFE0.o(.gcc_except_table*);\n        build/asm/data/cod/2F6C80.gcc_except_table.o(.gcc_except_table*);\n        cod_GCC_EXCEPT_TABLE_END = .;",
        "        cod_GCC_EXCEPT_TABLE_START = .;\n        build/asm/cod/000000.o(.gcc_except_table*);\n        build/asm/cod/29FFE0.o(.gcc_except_table*);\n        build/asm/data/cod/2F6C80.gcc_except_table.o(.gcc_except_table);\n        cod_GCC_EXCEPT_TABLE_END = .;\n        build/asm/data/cod/2F6C80.gcc_except_table.o(.gcc_except_table_pad);",
    )
    if shift == "data":
        line = f"        build/asm/data/cod/2A4D00.data.o({data_mid});"
        splat = replace_once(splat, line, line + f"\n        __shift_at = .;\n        . += 0x{shift_bytes:X};")

    sources = [ROOT / "decomp/asm/cod/000000.s", sectioned_text] + list((output.parent / "data-sources").glob("*.s"))
    all_text = "\n".join(path.read_text(encoding="utf-8") for path in sources)
    defined = set(re.findall(r"\b(?:glabel|dlabel)\s+(D_[0-9A-Fa-f]+)", all_text))
    referenced = set(re.findall(r"\b(D_[0-9A-Fa-f]+)\b", all_text))
    aliases: list[str] = []
    ranges = [
        (0x00100000, 0x0039FFE0, "cod_TEXT_START", "text"),
        (0x0039FFE0, 0x003A4D00, "cod_VUTEXT_START", "vutext"),
        (0x003A4D00, 0x003C8200, "cod_DATA_START", "data"),
        (0x003C8200, 0x003F6C80, "cod_RODATA_START", "rodata"),
        (0x003F6C80, 0x003F6D00, "cod_GCC_EXCEPT_TABLE_START", "gcc_except_table"),
        (0x003F6D00, 0x003FA880, "cod_SDATA_START", "sdata"),
        (0x003FA880, 0x003FC300, "cod_SBSS_START", "sbss"),
        (0x003FC300, 0x00716474, "cod_BSS_START", "bss"),
        # The end of .bss (_end, used by the startup code to clear .bss and to
        # place the heap) and the area right after it (the startup code returns
        # _end + 0x1400 as the stack address) must follow the image size.
        (0x00716474, 0x00726474, "cod_BSS_END", "after_end"),
    ]
    for symbol in sorted(referenced - defined):
        address = int(symbol[2:], 16)
        target = next(((base, start, cat) for start, end, base, cat in ranges if start <= address < end), None)
        if target:
            base, start, category = target
            delta = shift_bytes if (shift == category or (shift == "textstart" and category == "text")) and shift_address is not None and address >= shift_address else 0
            aliases.append(f"    {symbol} = {base} + 0x{address - start:X} + 0x{delta:X};")
        else:
            aliases.append(f"    {symbol} = 0x{address:X};")
    splat = splat.replace("    _gp = cod_SDATA_START + 0x7FF0;", "    _gp = cod_SDATA_START + 0x7FF0;\n" + "\n".join(aliases))

    splat = splat.replace("    .cod 0x100000 : AT(cod_ROM_START)", "    .cod 0x100000 : AT(cod_ROM_START) SUBALIGN(1)")
    splat = splat.replace("    .cod_bss ALIGN(cod_SDATA_END, 16) + 0x50 (NOLOAD) :", "    .cod_bss ALIGN(cod_SDATA_END, 16) + 0x50 (NOLOAD) : SUBALIGN(1)")
    # Diagnostic shifts at a section start (everything from that section on moves).
    # "end" moves only _end and what is computed from it (heap, startup stack).
    section_starts = {"rodata": "RODATA", "sdata": "SDATA", "sbss": "SBSS", "bss": "BSS"}
    insert = f"        __shift_at = .;\n        . += 0x{shift_bytes:X};\n"
    if shift in section_starts and not (shift == "bss" and shift_at is not None):
        splat = replace_once(splat, f"        cod_{section_starts[shift]}_START = .;",
                             insert + f"        cod_{section_starts[shift]}_START = .;")
    elif shift == "end":
        splat = replace_once(splat, "        . = ALIGN(., 16);\n        . += 0xA4;\n        cod_BSS_END = .;",
                             insert + "        . = ALIGN(., 16);\n        . += 0xA4;\n        cod_BSS_END = .;")
    splat = "ENTRY(_start)\n" + splat

    output.write_text(splat, encoding="utf-8", newline="\n")


BSS_SOURCE = ROOT / "decomp/asm/data/cod/003FC300.bss.s"


def first_bss_object_at(address: int) -> int:
    """Address of the first top-level .bss object at or after address."""
    for line in BSS_SOURCE.read_text(encoding="utf-8").splitlines():
        match = re.match(r"\s*nonmatching\s+D_([0-9a-fA-F]{8})\b", line)
        if match and int(match.group(1), 16) >= address:
            return int(match.group(1), 16)
    raise SystemExit(f"no .bss object starts at or after 0x{address:08X}")


def pad_bss(source: Path, output: Path, address: int, size: int) -> None:
    """Diagnostic: insert `size` bytes before the first .bss object at or after address."""
    target = first_bss_object_at(address)
    out: list[str] = []
    done = False
    for line in source.read_text(encoding="utf-8").splitlines():
        match = re.match(r"\s*nonmatching\s+D_([0-9a-fA-F]{8})\b", line)
        if match and not done and int(match.group(1), 16) == target:
            out += [".globl __shift_at", "__shift_at:", f"    .space 0x{size:X}", ""]
            done = True
        out.append(line)
    if not done:
        raise SystemExit(f"bss object 0x{target:08X} not found in {source}")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")


def sectionize_text(source: Path, output: Path) -> None:
    """Split the splat text stream into ordered per-function and gap sections."""
    lines = source.read_text(encoding="utf-8").splitlines()
    out: list[str] = []
    active = False
    start = 0
    size = 0
    pending: list[str] | None = None
    functions = 0
    # Index in `out` of an `.align N` seen between functions (in a gap) that is not yet
    # known to precede a function marker. If an instruction follows it instead (dead
    # code between functions, see docs/census/dead_code.tsv), it starts a new gap
    # section aligned through RELOC_ALIGN: an in-section `.align` would make the linker
    # realign the whole gap section and move everything after it.
    gap_align_index: int | None = None
    for line in lines:
        match = re.match(r"\s*nonmatching\s+([A-Za-z0-9_]+)\s*,\s*(0x[0-9a-fA-F]+)", line)
        if match:
            gap_align_index = None
            size = int(match.group(2), 16)
            align = None
            for index in range(len(out) - 1, max(-1, len(out) - 8), -1):
                tail = out[index + 1:]
                if out[index].lstrip().startswith(".align ") and all(not item.strip() or item.lstrip().startswith("/*") for item in tail):
                    align_match = re.search(r"\.align\s+(\d+)", out[index])
                    align = int(align_match.group(1)) if align_match else None
                    out.pop(index)
                    break
                if out[index].strip() and not out[index].lstrip().startswith("/*"):
                    break
            pending = [line]
            pending_align = align
            continue
        if pending is not None:
            pending.append(line)
            address = re.search(r"/\*\s*[0-9a-fA-F]+\s+([0-9a-fA-F]{8})\s+[0-9a-fA-F]{8}\s+\*/", line)
            if address:
                start = int(address.group(1), 16)
                out.append(f'.section .text.code_{start:08x}, "ax",@progbits')
                if pending_align is not None:
                    out.append(f"# RELOC_ALIGN .text.code_{start:08x} {pending_align}")
                out.extend(pending)
                pending = None
                pending_align = None
                active = True
                functions += 1
            continue
        if re.search(r"/\*\s*[0-9a-fA-F]+\s+0039[fF][fF][dD]8\s+[0-9a-fA-F]{8}\s+\*/", line):
            out.append('.section .text_pad, "ax",@progbits')
            gap_align_index = None
        if not active:
            align_match = re.match(r"\s*\.align\s+(\d+)\s*$", line)
            if align_match:
                gap_align_index = len(out)
                out.append(line)
                continue
            address = re.search(r"/\*\s*[0-9a-fA-F]+\s+([0-9a-fA-F]{8})\s+[0-9a-fA-F]{8}\s+\*/", line) or re.match(
                r"\s*\.word\s+0x[0-9a-fA-F]{8}\s+#\s*[0-9a-fA-F]+\s+([0-9a-fA-F]{8})\s", line
            )
            if address and gap_align_index is not None:
                gap_start = int(address.group(1), 16)
                align = int(re.search(r"\.align\s+(\d+)", out[gap_align_index]).group(1))
                out[gap_align_index:gap_align_index + 1] = [
                    f'.section .text.unassigned_{gap_start:08x}, "ax",@progbits',
                    f"# RELOC_ALIGN .text.unassigned_{gap_start:08x} {align}",
                ]
                gap_align_index = None
        out.append(line)
        end = re.match(r"\s*endlabel\s+([A-Za-z0-9_]+)", line)
        if end and active:
            gap = start + size
            out.append(f'.section .text.unassigned_{gap:08x}, "ax",@progbits')
            active = False
    if pending is not None:
        raise SystemExit("function marker has no address-bearing instruction")
    if functions == 0 or active:
        raise SystemExit(f"text source sectioning incomplete: functions={functions}, active={active}")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")


def sectionize_data(source: Path, output: Path) -> None:
    """Give each top-level splat data object an independently ordered section."""
    lines = source.read_text(encoding="utf-8").splitlines()
    out: list[str] = []
    count = 0
    pending_align: int | None = None
    for index, line in enumerate(lines):
        match = re.match(r"\s*nonmatching\s+D_([0-9a-fA-F]{8})\b", line)
        if match:
            address = match.group(1).lower()
            section = f".data.d_{address}"
            if pending_align is not None:
                out.append(f"# RELOC_ALIGN {section} {pending_align}")
                pending_align = None
            out.append(f'.section {section}, "wa",@progbits')
            count += 1
        if line.lstrip().startswith(".align "):
            align_match = re.search(r"\.align\s+(\d+)", line)
            next_item = None
            for candidate in lines[index + 1:]:
                stripped = candidate.strip()
                if not stripped or stripped.startswith("/*") or stripped.startswith("#"):
                    continue
                next_item = stripped
                break
            if next_item and re.match(r"nonmatching\s+D_[0-9a-fA-F]{8}\b", next_item):
                pending_align = int(align_match.group(1)) if align_match else None
                continue
        out.append(line)
    if count == 0:
        raise SystemExit(f"no data objects found in {source}")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")


SPLIT_LO = ROOT / "decomp/config/split_lo.txt"


def load_split_lo(path: Path) -> list[tuple[int, int]]:
    """Read decomp/config/split_lo.txt: instruction address and target address per line."""
    result = []
    if not path.exists():
        return result
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            address, target = line.split()[:2]
            result.append((int(address, 16), int(target, 16)))
    return result


def symbolize_code_addresses(source: Path, output: Path) -> None:
    """Replace explicit high/low address expressions with relocatable symbols."""
    text = source.read_text(encoding="utf-8")
    expression = re.compile(r"\(0x([0-9a-fA-F]{6,8})\s*(>>\s*16|&\s*0xFFFF)\)", re.IGNORECASE)
    address_targets = {
        0x007163C8, 0x007163D8, 0x007163E8, 0x007163F8, 0x00716408,
        0x00716418, 0x00716428, 0x00716438, 0x00716448, 0x00716458,
        0x00716468,
    }

    def replace(match: re.Match[str]) -> str:
        value = int(match.group(1), 16)
        if value not in address_targets:
            return match.group(0)
        relocation = "%hi" if match.group(2).startswith(">>") else "%lo"
        return f"{relocation}(D_{value:08X})"

    text = expression.sub(replace, text)
    # lui/addiu pairs that spimdisasm left as plain numbers (the pairing was hidden
    # by an FPU load in between). Each entry: lui address, low-half address, target.
    split_pairs = [
        (0x002E8BDC, 0x002E8BEC, 0x006CC610),  # lui $a0, 0x6D ... addiu $a0, $a0, -0x39F0
    ]
    lines = text.split("\n")
    by_address = {}
    for index, line in enumerate(lines):
        match = ADDRESS_COMMENT.match(line)
        if match:
            by_address[int(match.group(1), 16)] = index
    for hi_address, lo_address, target in split_pairs:
        hi_value = (target + 0x8000) >> 16
        lo_value = target - (hi_value << 16)
        hi_old = f", (0x{hi_value << 16:X} >> 16)"
        lo_old = f", -0x{-lo_value:X}" if lo_value < 0 else f", 0x{lo_value:X}"
        for address, old, new in ((hi_address, hi_old, f", %hi(D_{target:08X})"),
                                  (lo_address, lo_old, f", %lo(D_{target:08X})")):
            index = by_address.get(address)
            if index is None or not lines[index].rstrip().endswith(old):
                raise SystemExit(f"code address pair at 0x{address:08X} does not match the expected instruction")
            line = lines[index].rstrip()
            lines[index] = line[: len(line) - len(old)] + new
    # Low halves whose %hi was loaded before a jump (jump-table cases, loops):
    # spimdisasm left the immediate as a plain number.
    for lo_address, target in load_split_lo(SPLIT_LO):
        index = by_address.get(lo_address)
        hi_value = (target + 0x8000) >> 16
        lo_value = target - (hi_value << 16)
        raw = f"-0x{-lo_value:X}" if lo_value < 0 else f"0x{lo_value:X}"
        if index is None:
            raise SystemExit(f"split low half at 0x{lo_address:08X}: instruction not found")
        line = lines[index].rstrip()
        pattern = re.compile(r", " + re.escape(raw) + r"(\(\$\w+\))?$")
        match = pattern.search(line)
        if not match:
            raise SystemExit(f"split low half at 0x{lo_address:08X} does not hold {raw}: {line!r}")
        lines[index] = line[: match.start()] + f", %lo(D_{target:08X})" + (match.group(1) or "")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(lines), encoding="utf-8", newline="\n")


ADDRESS_COMMENT = re.compile(r"^\s*/\*\s*[0-9a-fA-F]+\s+([0-9a-fA-F]{8})(?:\s+[0-9a-fA-F]{8})?\s*\*/\s*(.*)$")


def decode_asm_string(body: str) -> bytes:
    """Decode the contents of a GAS string literal (without the quotes)."""
    out = bytearray()
    i = 0
    simple = {"n": 10, "t": 9, "r": 13, "b": 8, "f": 12, '"': 34, "\\": 92}
    while i < len(body):
        ch = body[i]
        if ch != "\\":
            out += ch.encode("latin-1")
            i += 1
            continue
        nxt = body[i + 1]
        if nxt in "xX":
            j = i + 2
            while j < len(body) and body[j] in "0123456789abcdefABCDEF":
                j += 1
            out.append(int(body[i + 2:j], 16) & 0xFF)
            i = j
        elif nxt in "01234567":
            j = i + 1
            while j < len(body) and j < i + 4 and body[j] in "01234567":
                j += 1
            out.append(int(body[i + 1:j], 8) & 0xFF)
            i = j
        else:
            out.append(simple.get(nxt, ord(nxt)))
            i += 2
    return bytes(out)


def directive_bytes(text: str) -> bytes | None:
    """Bytes emitted by one data directive line, or None for anything else."""
    text = text.split("#", 1)[0].strip()
    match = re.match(r"\.(byte|short|half|word|ascii|asciz)\s+(.*)$", text)
    if not match:
        return None
    kind, args = match.groups()
    if kind in ("ascii", "asciz"):
        literal = re.fullmatch(r'"((?:[^"\\]|\\.)*)"', args.strip())
        if not literal:
            return None
        data = decode_asm_string(literal.group(1))
        return data + b"\0" if kind == "asciz" else data
    size = {"byte": 1, "short": 2, "half": 2, "word": 4}[kind]
    out = bytearray()
    for item in args.split(","):
        item = item.strip()
        if not re.fullmatch(r"-?(0x[0-9a-fA-F]+|\d+)", item):
            return None  # symbolic operand: not a plain constant
        out += (int(item, 0) & ((1 << (8 * size)) - 1)).to_bytes(size, "little")
    return bytes(out)


def load_pointer_words(path: Path | None) -> set[int]:
    if path is None:
        return set()
    result = set()
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            result.add(int(line.split()[0], 16))
    return result


def force_pointer_words(lines: list[str], pointers: set[int]) -> tuple[list[str], set[int]]:
    """Re-emit the 4 bytes at each listed address as one `.word D_xxxxxxxx`.

    splat sometimes types a pointer field as bytes, halfwords or a short string
    (for example when its bytes look like text). The value is rebuilt from the
    source bytes themselves, so the build stays independent of the target ELF.
    """
    out: list[str] = []
    done: set[int] = set()
    i = 0
    while i < len(lines):
        match = ADDRESS_COMMENT.match(lines[i])
        address = int(match.group(1), 16) if match else None
        if address not in pointers:
            out.append(lines[i])
            i += 1
            continue
        raw = bytearray()
        j = i
        while j < len(lines) and len(raw) < 4:
            current = ADDRESS_COMMENT.match(lines[j])
            body = current.group(2) if current else lines[j]
            if j > i and current and not body.strip():
                break  # comment-only line: the directive run has ended
            data = directive_bytes(body)
            if data is None:
                if body.strip() and not body.strip().startswith("/*"):
                    raise SystemExit(f"pointer word at 0x{address:08X}: unexpected line {lines[j]!r}")
                j += 1
                continue
            raw += data
            j += 1
        if len(raw) != 4:
            raise SystemExit(f"pointer word at 0x{address:08X} does not cover exactly 4 source bytes ({len(raw)})")
        value = int.from_bytes(raw, "little")
        if not (0x00100000 <= value < 0x00716474):
            raise SystemExit(f"pointer word at 0x{address:08X} holds 0x{value:08X}, outside the loaded image")
        prefix = lines[i][: lines[i].index("*/") + 2]
        out.append(f"{prefix} .word D_{value:08X}")
        done.add(address)
        i = j
    return out, done


def symbolize_words(source: Path, output: Path, pointer_list: Path | None = None,
                    literal_list: Path | None = None) -> None:
    """Turn aligned data words pointing into the loaded image into relocations."""
    pattern = re.compile(r"(\.word\s+)0x([0-9a-fA-F]{8})(\b)")

    def replace(match: re.Match[str]) -> str:
        value = int(match.group(2), 16)
        if 0x00100000 <= value < 0x00716474 and value % 4 == 0:
            return f"{match.group(1)}D_{value:08X}{match.group(3)}"
        return match.group(0)

    lines = source.read_text(encoding="utf-8").splitlines()
    pointers = load_pointer_words(pointer_list)
    if pointers:
        lines, _ = force_pointer_words(lines, pointers)
    lines = pattern.sub(replace, "\n".join(lines)).splitlines()
    # Last, so that the generic pointer pass above cannot symbolize them again.
    singles, ranges = load_literal_words(literal_list)
    if singles or ranges:
        lines = force_literal_words(lines, singles, ranges)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def load_literal_words(path: Path | None) -> tuple[set[int], list[tuple[int, int]]]:
    """Read decomp/config/literal_words.txt: single addresses and START-END blocks (end exclusive)."""
    singles: set[int] = set()
    ranges: list[tuple[int, int]] = []
    if path is None:
        return singles, ranges
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        item = line.split()[0]
        if "-" in item:
            lo, hi = (int(x, 16) for x in item.split("-", 1))
            ranges.append((lo, hi))
        else:
            singles.add(int(item, 16))
    return singles, ranges


SYMBOL_WORD = re.compile(r"^(\s*/\*\s*[0-9a-fA-F]+\s+([0-9a-fA-F]{8})(?:\s+([0-9a-fA-F]{8}))?\s*\*/\s*)\.word\s+([A-Za-z_][\w.]*(?:\s*[+-]\s*(?:0x[0-9a-fA-F]+|\d+))?)\s*$")


def force_literal_words(lines: list[str], singles: set[int], ranges: list[tuple[int, int]]) -> list[str]:
    """Re-emit symbolized `.word sym` lines at the listed addresses as plain numbers.

    splat turns any word whose value falls inside the image into a symbol. Inside
    embedded code (kernel routines, the IOP module) and numeric tables that
    corrupts the bytes as soon as the image moves. The value comes from the raw
    bytes splat records in the line comment, so the target ELF is not read.
    """
    out: list[str] = []
    for line in lines:
        match = SYMBOL_WORD.match(line)
        if match:
            address = int(match.group(2), 16)
            if address in singles or any(lo <= address < hi for lo, hi in ranges):
                raw = match.group(3)
                if raw is None:
                    raise SystemExit(f"literal word at 0x{address:08X} has no raw bytes in its comment")
                value = int.from_bytes(bytes.fromhex(raw), "little")
                out.append(f"{match.group(1)}.word 0x{value:08X}")
                continue
        out.append(line)
    return out


def trim_sbss_boundary(source: Path, output: Path) -> None:
    """Keep the final 0x58-byte alignment gap outside the target .sbss range."""
    text = source.read_text(encoding="utf-8")
    text, count = re.subn(r"(nonmatching D_003FC2A0, )0x60", r"\g<1>0x8", text, count=1)
    text, space_count = re.subn(r"(\.space\s+)0x60(?=\s*(?:#.*)?$)", r"\g<1>0x08", text, count=1, flags=re.MULTILINE)
    if count != 1 or space_count != 1:
        raise SystemExit("could not isolate the final .sbss alignment object")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(text, encoding="utf-8", newline="\n")


def split_vutext_padding(source: Path, output: Path) -> None:
    """Move the target's final 0x50 data pad out of the VU ELF section."""
    text = source.read_text(encoding="utf-8")
    marker = ".word "
    lines = text.splitlines()
    inserted = False
    out: list[str] = []
    for line in lines:
        if not inserted and marker in line and "0x003a4cb0" in line.lower():
            out.append('.section .vutext_pad,"a",@progbits')
            inserted = True
        out.append(line)
    if not inserted:
        raise SystemExit("could not locate the VU trailing data padding at 0x003A4CB0")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")


def split_section_at(source: Path, output: Path, address: int, section: str, flags: str) -> None:
    """Move a trailing zero range into a linker-only padding input section."""
    lines = source.read_text(encoding="utf-8").splitlines()
    out: list[str] = []
    inserted = False
    object_marker = re.compile(rf"\s*nonmatching\s+D_{address:08X}\b", re.IGNORECASE)
    exact_object_start = any(object_marker.match(line) for line in lines)
    pattern = rf"/\*\s*[0-9a-fA-F]+\s+{address:08x}\b"
    pending_endlabel_index = None
    if not exact_object_start:
        target_index = next((i for i, line in enumerate(lines) if re.search(pattern, line, re.IGNORECASE)), None)
        if target_index is not None:
            pending_endlabel_index = next((i for i in range(target_index + 1, len(lines)) if re.match(r"\s*enddlabel\s+", lines[i])), None)
    for index, line in enumerate(lines):
        if pending_endlabel_index == index:
            continue
        is_object_start = exact_object_start and object_marker.match(line)
        if not inserted and (is_object_start or (not exact_object_start and re.search(pattern, line, re.IGNORECASE))):
            if pending_endlabel_index is not None:
                out.append(lines[pending_endlabel_index])
            out.append(f'.section {section}, "{flags}",@progbits')
            inserted = True
        out.append(line)
    if not inserted:
        raise SystemExit(f"could not split section at {address:#010x} in {source}")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")


def patch_elf(elf_path: Path, layout_path: Path, shift_json: Path | None, shift_bytes: int = 16) -> None:
    blob = bytearray(elf_path.read_bytes())
    layout = json.loads(layout_path.read_text(encoding="utf-8"))
    delta = shift_bytes if shift_json is not None else 0
    at = int(layout.get("shift_at", 0)) if delta else None
    if blob[:6] != b"\x7fELF\x01\x01":
        raise SystemExit("container is not ELF32 little-endian")
    entry = int(layout["entry"])
    filesz = int(layout["filesz"])
    memsz = int(layout["memsz"])
    gp = int(layout["gp"])
    # The versioned container defines the suffix layout. Only its embedded
    # PT_LOAD size is needed as the baseline for the linked payload delta.
    phoff = struct.unpack_from("<I", blob, 28)[0]
    phentsize, phnum = struct.unpack_from("<HH", blob, 42)
    base_filesz = None
    for i in range(phnum):
        phdr = phoff + i * phentsize
        if struct.unpack_from("<I", blob, phdr)[0] == 1:
            base_filesz = struct.unpack_from("<I", blob, phdr + 16)[0]
            break
    if base_filesz is None:
        raise SystemExit("versioned container has no PT_LOAD")
    suffix_delta = filesz - base_filesz
    ref_shoff = struct.unpack_from("<I", blob, 32)[0]
    shoff = ref_shoff + suffix_delta
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", blob, 46)
    names_hdr = shoff + shstrndx * shentsize
    names_off, names_size = struct.unpack_from("<II", blob, names_hdr + 16)
    names_off += suffix_delta
    names = bytes(blob[names_off:names_off + names_size])

    # Rebuild the whole ELF container by moving its fixed non-load suffix.
    # The PT_LOAD payload was already emitted from the linker output.
    struct.pack_into("<I", blob, 32, shoff)
    struct.pack_into("<I", blob, 24, entry)
    load_headers = []
    phoff = struct.unpack_from("<I", blob, 28)[0]
    phentsize, phnum = struct.unpack_from("<HH", blob, 42)
    for i in range(phnum):
        off = phoff + i * phentsize
        p_type = struct.unpack_from("<I", blob, off)[0]
        if p_type == 1:
            load_headers.append(off)
    if len(load_headers) != 1:
        raise SystemExit(f"expected one PT_LOAD, found {len(load_headers)}")
    ph = load_headers[0]
    struct.pack_into("<I", blob, ph + 16, filesz)
    struct.pack_into("<I", blob, ph + 20, memsz)

    sizes = {
        ".text": ("text_start", "text_end"),
        ".vutext": ("vutext_start", "vutext_end"),
        ".data": ("data_start", "data_end"),
        ".rodata": ("rodata_start", "rodata_end"),
        ".gcc_except_table": ("except_start", "except_end"),
        ".sdata": ("sdata_start", "sdata_end"),
        ".sbss": ("sbss_start", "sbss_end"),
        ".bss": ("bss_start", "bss_end"),
    }
    segment_vma = 0x100000
    segment_file = 0x1000
    for i in range(shnum):
        off = shoff + i * shentsize
        nameoff = struct.unpack_from("<I", blob, off)[0]
        end = names.find(b"\0", nameoff)
        name = names[nameoff:end].decode("ascii", "replace") if end >= 0 else ""
        sh_type = struct.unpack_from("<I", blob, off + 4)[0]
        sh_addr = struct.unpack_from("<I", blob, off + 12)[0]
        sh_offset = struct.unpack_from("<I", blob, off + 16)[0]
        if name in sizes:
            start_key, end_key = sizes[name]
            start, end_addr = int(layout[start_key]), int(layout[end_key])
            struct.pack_into("<I", blob, off + 12, start)
            struct.pack_into("<I", blob, off + 20, end_addr - start)
            struct.pack_into("<I", blob, off + 16, segment_file + start - segment_vma)
        elif suffix_delta and sh_offset >= segment_file + base_filesz:
            struct.pack_into("<I", blob, off + 16, sh_offset + suffix_delta)
        elif delta and sh_addr >= at and sh_addr != 0:
            struct.pack_into("<I", blob, off + 12, sh_addr + delta)
        # .reginfo's final word is the linker-selected _gp value.
        if name == ".reginfo":
            reg_offset = struct.unpack_from("<I", blob, off + 16)[0]
            struct.pack_into("<I", blob, reg_offset + 20, gp)

    if shift_json is not None:
        shift_json.write_text(json.dumps({"at": f"0x{at:08x}", "bytes": delta}, separators=(",", ":")) + "\n", encoding="ascii")
    elf_path.write_bytes(blob)


def main() -> int:
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest="cmd", required=True)
    l = sub.add_parser("linker")
    l.add_argument("--shift", choices=("text", "textstart", "data", "vutext", "rodata", "sdata", "sbss", "bss", "end"))
    l.add_argument("--output", type=Path, required=True)
    l.add_argument("--text-source", type=Path, required=True)
    l.add_argument("--data-source", type=Path, required=True)
    l.add_argument("--shift-at", type=lambda x: int(x, 0),
                   help="only with --shift data: insert before the first .data object at or after this address")
    l.add_argument("--shift-bytes", type=lambda x: int(x, 0), default=16,
                   help="bytes inserted (multiple of 16; 0x800 keeps every original section alignment)")
    s = sub.add_parser("sectionize")
    s.add_argument("--source", type=Path, required=True)
    s.add_argument("--output", type=Path, required=True)
    d = sub.add_parser("sectionize-data")
    d.add_argument("--source", type=Path, required=True)
    d.add_argument("--output", type=Path, required=True)
    b = sub.add_parser("trim-sbss")
    b.add_argument("--source", type=Path, required=True)
    b.add_argument("--output", type=Path, required=True)
    v = sub.add_parser("split-vutext")
    v.add_argument("--source", type=Path, required=True)
    v.add_argument("--output", type=Path, required=True)
    q = sub.add_parser("split-at")
    q.add_argument("--source", type=Path, required=True)
    q.add_argument("--output", type=Path, required=True)
    q.add_argument("--address", type=lambda x: int(x, 0), required=True)
    q.add_argument("--section", required=True)
    q.add_argument("--flags", default="a")
    w = sub.add_parser("symbolize-words")
    w.add_argument("--source", type=Path, required=True)
    w.add_argument("--output", type=Path, required=True)
    w.add_argument("--pointers", type=Path, help="list of addresses whose 4 bytes are a pointer (decomp/config/pointer_words.txt)")
    w.add_argument("--literals", type=Path, help="addresses/blocks that are not pointers (decomp/config/literal_words.txt)")
    c = sub.add_parser("symbolize-code-addresses")
    c.add_argument("--source", type=Path, required=True)
    c.add_argument("--output", type=Path, required=True)
    pb = sub.add_parser("pad-bss")
    pb.add_argument("--source", type=Path, required=True)
    pb.add_argument("--output", type=Path, required=True)
    pb.add_argument("--address", type=lambda x: int(x, 0), required=True)
    pb.add_argument("--bytes", type=lambda x: int(x, 0), required=True)
    p = sub.add_parser("patch")
    p.add_argument("--elf", type=Path, required=True)
    p.add_argument("--layout", type=Path, required=True)
    p.add_argument("--shift-json", type=Path)
    p.add_argument("--shift-bytes", type=lambda x: int(x, 0), default=16)
    args = parser.parse_args()
    if args.cmd == "linker":
        if args.shift_bytes <= 0 or args.shift_bytes % 16:
            raise SystemExit("--shift-bytes must be a positive multiple of 16")
        if args.shift_at is not None and args.shift not in ("data", "bss"):
            raise SystemExit("--shift-at is only supported with --shift data or bss")
        linker_script(args.shift, args.output, args.text_source, args.data_source, args.shift_bytes, args.shift_at)
    elif args.cmd == "sectionize":
        sectionize_text(args.source, args.output)
    elif args.cmd == "sectionize-data":
        sectionize_data(args.source, args.output)
    elif args.cmd == "trim-sbss":
        trim_sbss_boundary(args.source, args.output)
    elif args.cmd == "split-vutext":
        split_vutext_padding(args.source, args.output)
    elif args.cmd == "split-at":
        split_section_at(args.source, args.output, args.address, args.section, args.flags)
    elif args.cmd == "symbolize-words":
        symbolize_words(args.source, args.output, args.pointers, args.literals)
    elif args.cmd == "pad-bss":
        pad_bss(args.source, args.output, args.address, args.bytes)
    elif args.cmd == "symbolize-code-addresses":
        symbolize_code_addresses(args.source, args.output)
    else:
        patch_elf(args.elf, args.layout, args.shift_json, args.shift_bytes)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
