#!/usr/bin/env python3
"""Extract the SYSTEM.CNF boot ELF to the Git-ignored local-data directory."""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
from pathlib import Path
from typing import BinaryIO


ROOT = Path(__file__).resolve().parents[2]
EXPECTED_ISO_SHA256 = "c264aa89d3681d0f7893d546d1a3c8d4d16078a268c8c5bab5b4ce47d4804a4d"
SECTOR_SIZE = 2048


def hash_file(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def read_at(source: BinaryIO, offset: int, size: int) -> bytes:
    source.seek(offset)
    data = source.read(size)
    if len(data) != size:
        raise ValueError(f"short read at offset {offset}: wanted {size}, got {len(data)}")
    return data


def read_primary_volume_descriptor(source: BinaryIO) -> bytes:
    for sector in range(16, 80):
        descriptor = read_at(source, sector * SECTOR_SIZE, SECTOR_SIZE)
        if descriptor[1:6] != b"CD001" or descriptor[6] != 1:
            continue
        if descriptor[0] == 1:
            return descriptor
        if descriptor[0] == 255:
            break
    raise ValueError("ISO9660 primary volume descriptor not found")


def directory_records(data: bytes):
    offset = 0
    while offset < len(data):
        record_size = data[offset]
        if record_size == 0:
            offset = ((offset // SECTOR_SIZE) + 1) * SECTOR_SIZE
            continue
        if record_size < 34 or offset + record_size > len(data):
            raise ValueError(f"invalid ISO directory record at byte {offset}")
        record = data[offset : offset + record_size]
        name_size = record[32]
        if 33 + name_size > record_size:
            raise ValueError(f"invalid ISO filename at byte {offset}")
        raw_name = record[33 : 33 + name_size]
        name = "" if raw_name in (b"\x00", b"\x01") else raw_name.decode("ascii")
        yield {
            "name": name,
            "lba": struct.unpack_from("<I", record, 2)[0],
            "size": struct.unpack_from("<I", record, 10)[0],
            "flags": record[25],
        }
        offset += record_size


def load_iso_entry(source: BinaryIO, entry: dict) -> bytes:
    if entry["flags"] & 0x80:
        raise ValueError(f"multi-extent file is not supported: {entry['name']}")
    return read_at(source, entry["lba"] * SECTOR_SIZE, entry["size"])


def lookup_entry(source: BinaryIO, directory_entry: dict, wanted: str) -> dict:
    directory = load_iso_entry(source, directory_entry)
    for entry in directory_records(directory):
        if entry["name"].split(";", 1)[0].casefold() == wanted.split(";", 1)[0].casefold():
            return entry
    raise FileNotFoundError(f"ISO path component not found: {wanted}")


def boot_elf_metadata(data: bytes) -> dict:
    if data[:4] != b"\x7fELF":
        raise ValueError("SYSTEM.CNF boot file is not an ELF")
    if data[4] != 1 or data[5] != 1:
        raise ValueError("expected a 32-bit little-endian ELF")
    fields = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)
    e_type, e_machine, _version, entry, phoff, _shoff, _flags, _ehsize, phentsize, phnum, *_ = fields
    segments = []
    for index in range(phnum):
        pos = phoff + index * phentsize
        if pos + 32 > len(data):
            raise ValueError("ELF program-header table extends past the boot file")
        p_type, _offset, vaddr, paddr, filesz, memsz, flags, _align = struct.unpack_from("<IIIIIIII", data, pos)
        if p_type == 1:
            segments.append({
                "vaddr": f"0x{vaddr:08X}",
                "paddr": f"0x{paddr:08X}",
                "file_size": filesz,
                "memory_size": memsz,
                "flags": f"0x{flags:X}",
            })
    return {
        "class": "ELF32",
        "endianness": "little",
        "type": e_type,
        "machine": e_machine,
        "entry": f"0x{entry:08X}",
        "load_segments": segments,
    }


def read_boot_elf(iso_path: Path) -> tuple[str, str, bytes]:
    """Return (boot path, file name, bytes) of the ELF named by SYSTEM.CNF. Does not check the ISO hash."""
    with iso_path.open("rb") as source:
        pvd = read_primary_volume_descriptor(source)
        root_record_size = pvd[156]
        root_record = pvd[156 : 156 + root_record_size]
        root_entry = {
            "name": "/",
            "lba": struct.unpack_from("<I", root_record, 2)[0],
            "size": struct.unpack_from("<I", root_record, 10)[0],
            "flags": root_record[25],
        }
        system_cnf_entry = lookup_entry(source, root_entry, "SYSTEM.CNF")
        system_cnf = load_iso_entry(source, system_cnf_entry).decode("ascii", errors="strict")
        boot_line = next((line for line in system_cnf.splitlines() if line.strip().upper().startswith("BOOT2")), None)
        if boot_line is None or "=" not in boot_line:
            raise ValueError("BOOT2 entry not found in SYSTEM.CNF")
        boot_path = boot_line.split("=", 1)[1].strip()
        boot_path = boot_path.split(":", 1)[-1].strip().lstrip("/\\").replace("/", "\\")
        parts = [part for part in boot_path.split("\\") if part]
        if not parts:
            raise ValueError("empty boot path in SYSTEM.CNF")
        current = root_entry
        for part in parts:
            current = lookup_entry(source, current, part)
        if current["flags"] & 2:
            raise ValueError("SYSTEM.CNF boot path points to a directory")
        elf = load_iso_entry(source, current)
    return boot_path, parts[-1].split(";", 1)[0], elf


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--iso", type=Path, required=True, help="owner's local PS2 ISO")
    args = parser.parse_args()
    iso_path = args.iso.absolute()
    iso_hash = hash_file(iso_path)
    if iso_hash != EXPECTED_ISO_SHA256:
        raise SystemExit(f"ISO SHA-256 mismatch: {iso_hash}")
    boot_path, boot_name, elf = read_boot_elf(iso_path)

    elf_hash = hashlib.sha256(elf).hexdigest()
    metadata = boot_elf_metadata(elf)
    local_root = (ROOT / "local-data").resolve()
    output_dir = local_root / "target"
    output_path = (output_dir / boot_name).resolve()
    if local_root not in output_path.parents:
        raise ValueError("output path escaped local-data")
    output_dir.mkdir(parents=True, exist_ok=True)
    if output_path.exists():
        if hash_file(output_path) != elf_hash:
            raise FileExistsError(f"refusing to overwrite different local file: {output_path}")
    else:
        output_path.write_bytes(elf)

    manifest = {
        "source_iso_sha256": iso_hash,
        "boot_path": boot_path,
        "boot_file_size": len(elf),
        "boot_file_sha256": elf_hash,
        "elf": metadata,
    }
    (output_dir / "boot-manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"Extracted local boot ELF: {output_path}")
    print(f"ISO SHA-256: {iso_hash}")
    print(f"ELF SHA-256: {elf_hash}")
    print(f"ELF entry: {metadata['entry']}; load segments: {len(metadata['load_segments'])}")
    print("Output is under local-data/ and is Git-ignored.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

