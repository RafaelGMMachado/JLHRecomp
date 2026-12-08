#!/usr/bin/env python3
"""Extract an ISO9660 image under local-data and write a deterministic manifest."""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path, PurePosixPath
from typing import BinaryIO

ROOT = Path(__file__).resolve().parents[2]
LOCAL_DATA = ROOT / "local-data"
EXPECTED_ISO_SHA256 = "c264aa89d3681d0f7893d546d1a3c8d4d16078a268c8c5bab5b4ce47d4804a4d"
SECTOR_SIZE = 2048
CHUNK_SIZE = 1024 * 1024


def sha256_path(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(CHUNK_SIZE), b""):
            digest.update(chunk)
    return digest.hexdigest()


def read_at(stream: BinaryIO, offset: int, size: int) -> bytes:
    stream.seek(offset)
    data = stream.read(size)
    if len(data) != size:
        raise ValueError(f"short read at offset {offset}: expected {size}, got {len(data)}")
    return data


def both_endian_u32(record: bytes, offset: int) -> int:
    little = int.from_bytes(record[offset : offset + 4], "little")
    big = int.from_bytes(record[offset + 4 : offset + 8], "big")
    if little != big:
        raise ValueError(f"ISO both-endian field disagrees at record offset {offset}")
    return little


def find_pvd(stream: BinaryIO) -> bytes:
    for sector in range(16, 80):
        descriptor = read_at(stream, sector * SECTOR_SIZE, SECTOR_SIZE)
        if descriptor[1:6] != b"CD001" or descriptor[6] != 1:
            continue
        if descriptor[0] == 1:
            return descriptor
        if descriptor[0] == 255:
            break
    raise ValueError("ISO9660 primary volume descriptor not found")


def decode_records(data: bytes) -> list[dict]:
    records: list[dict] = []
    offset = 0
    while offset < len(data):
        length = data[offset]
        if length == 0:
            offset = ((offset // SECTOR_SIZE) + 1) * SECTOR_SIZE
            continue
        if length < 34 or offset + length > len(data):
            raise ValueError(f"invalid ISO9660 directory record at offset {offset}")
        record = data[offset : offset + length]
        name_length = record[32]
        if 33 + name_length > length:
            raise ValueError(f"invalid ISO9660 identifier at offset {offset}")
        raw_name = record[33 : 33 + name_length]
        if raw_name in (b"\x00", b"\x01"):
            offset += length
            continue
        name = raw_name.decode("ascii", errors="strict")
        if record[26] != 0 or record[27] != 0:
            raise ValueError(f"interleaved ISO file not supported: {name}")
        records.append({
            "name": name,
            "lba": both_endian_u32(record, 2),
            "size": both_endian_u32(record, 10),
            "flags": record[25],
        })
        offset += length
    return records


def group_extents(records: list[dict]) -> list[dict]:
    grouped: list[dict] = []
    i = 0
    while i < len(records):
        current = records[i]
        item = {**current, "extents": [{"lba": current["lba"], "size": current["size"]}]}
        i += 1
        while item["flags"] & 0x80:
            if i >= len(records) or records[i]["name"] != item["name"]:
                raise ValueError(f"incomplete multi-extent ISO file: {item['name']}")
            next_extent = records[i]
            if next_extent["flags"] & 2:
                raise ValueError(f"multi-extent directory unsupported: {item['name']}")
            item["extents"].append({"lba": next_extent["lba"], "size": next_extent["size"]})
            item["flags"] = next_extent["flags"]
            i += 1
        item["size"] = sum(extent["size"] for extent in item["extents"])
        grouped.append(item)
    return grouped


def read_entry(stream: BinaryIO, entry: dict) -> bytes:
    data = bytearray()
    for extent in entry.get("extents", [{"lba": entry["lba"], "size": entry["size"]}]):
        data.extend(read_at(stream, extent["lba"] * SECTOR_SIZE, extent["size"]))
    return bytes(data)


def safe_relpath(parent: PurePosixPath, name: str) -> PurePosixPath:
    if name in ("", ".", "..") or any(char in name for char in '\\/:<>"|?*'):
        raise ValueError(f"unsafe ISO path component: {name!r}")
    return parent / name


def extract_file(stream: BinaryIO, entry: dict, destination: Path) -> str:
    digest = hashlib.sha256()
    total = 0
    destination.parent.mkdir(parents=True, exist_ok=True)
    with destination.open("xb") as out:
        for extent in entry["extents"]:
            stream.seek(extent["lba"] * SECTOR_SIZE)
            remaining = extent["size"]
            while remaining:
                chunk = stream.read(min(CHUNK_SIZE, remaining))
                if not chunk:
                    raise ValueError(f"short ISO file data for {entry['name']}")
                out.write(chunk)
                digest.update(chunk)
                remaining -= len(chunk)
                total += len(chunk)
    if total != entry["size"]:
        raise ValueError(f"size mismatch for {entry['name']}: {total} != {entry['size']}")
    return digest.hexdigest()


def check_local_path(path: Path, label: str) -> Path:
    local_root = LOCAL_DATA.resolve()
    resolved = path.resolve()
    try:
        relative = resolved.relative_to(local_root)
    except ValueError as exc:
        raise ValueError(f"{label} must be inside {local_root}") from exc
    if not relative.parts:
        raise ValueError(f"{label} cannot be local-data itself")
    return resolved


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--iso", type=Path, required=True, help="owner's local ISO image")
    parser.add_argument("--output", type=Path, required=True, help="empty output directory under local-data")
    parser.add_argument("--manifest", type=Path, required=True, help="new JSON manifest under local-data")
    args = parser.parse_args()

    iso_path = args.iso.absolute()
    output_root = check_local_path(args.output, "output")
    manifest_path = check_local_path(args.manifest, "manifest")
    if output_root.exists() and any(output_root.iterdir()):
        raise ValueError(f"output directory is not empty: {output_root}")
    if manifest_path.exists():
        raise FileExistsError(f"manifest already exists: {manifest_path}")
    if output_root == manifest_path or output_root in manifest_path.parents:
        raise ValueError("manifest must be outside the extracted tree")

    iso_hash = sha256_path(iso_path)
    if iso_hash != EXPECTED_ISO_SHA256:
        raise ValueError(f"ISO SHA-256 mismatch: {iso_hash}")

    output_root.mkdir(parents=True, exist_ok=True)
    manifest_entries: list[dict] = []
    visited_dirs: set[tuple[int, int]] = set()
    file_count = 0
    byte_count = 0

    with iso_path.open("rb") as stream:
        pvd = find_pvd(stream)
        volume_id = pvd[40:72].decode("ascii", errors="replace").strip()
        root_record = pvd[156 : 156 + pvd[156]]
        root_entry = {
            "name": "/",
            "lba": both_endian_u32(root_record, 2),
            "size": both_endian_u32(root_record, 10),
            "flags": root_record[25],
        }

        def walk(directory: dict, rel_dir: PurePosixPath) -> None:
            nonlocal file_count, byte_count
            key = (directory["lba"], directory["size"])
            if key in visited_dirs:
                raise ValueError(f"repeated ISO directory extent at {rel_dir}")
            visited_dirs.add(key)
            entries = group_extents(decode_records(read_entry(stream, directory)))
            seen: set[str] = set()
            for entry in entries:
                rel_path = safe_relpath(rel_dir, entry["name"])
                key_name = str(rel_path).casefold()
                if key_name in seen:
                    raise ValueError(f"case-insensitive output collision: {rel_path}")
                seen.add(key_name)
                if entry["flags"] & 2:
                    out_dir = output_root.joinpath(*rel_path.parts)
                    out_dir.mkdir(parents=True, exist_ok=True)
                    manifest_entries.append({"path": str(rel_path), "type": "directory", "lba": entry["lba"], "size": entry["size"]})
                    walk(entry, rel_path)
                else:
                    out_file = output_root.joinpath(*rel_path.parts)
                    digest = extract_file(stream, entry, out_file)
                    file_count += 1
                    byte_count += entry["size"]
                    manifest_entries.append({
                        "path": str(rel_path),
                        "type": "file",
                        "size": entry["size"],
                        "sha256": digest,
                        "extents": entry["extents"],
                    })
                    if file_count % 250 == 0:
                        print(f"Extracted {file_count} files ({byte_count:,} bytes)", flush=True)

        walk(root_entry, PurePosixPath())

    manifest_entries.sort(key=lambda item: (item["path"].casefold(), item["type"]))
    manifest = {
        "iso_sha256": iso_hash,
        "volume_id": volume_id,
        "files": file_count,
        "file_bytes": byte_count,
        "entries": manifest_entries,
    }
    manifest_path.parent.mkdir(parents=True, exist_ok=True)
    manifest_path.write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"ISO: {iso_hash}")
    print(f"Volume: {volume_id}")
    print(f"Extracted: {file_count} files, {byte_count:,} bytes")
    print(f"Manifest: {manifest_path}")
    print("Output remains under local-data/ and is Git-ignored.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, ValueError, FileExistsError) as exc:
        print(f"ISO extraction failed: {exc}", file=sys.stderr)
        raise SystemExit(2)
