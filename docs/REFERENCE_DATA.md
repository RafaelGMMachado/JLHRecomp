# External references

## Existing RetroAchievements mapping

Source directory: `<RetroAchievements folder>\PS2_Justice_League_Heroes\`.

The initial inventory found documentation, CSV/TXT memory maps, Python tools, logs, savestates, and memory captures. `projeto.json` records serial `SLUS-21304` and the RetroAchievements game ID `21015`. The local README describes reading Emotion Engine RAM from PCSX2 savestates and live capture. These notes can guide runtime observation, but addresses and labels are not proof of code identity or binary layout; cite and revalidate each fact used by the decompilation.

Useful findings already cross-checked into the Phase 2 plan: the README documents 32 MiB of EE RAM, RA offsets `0x00000000..0x01FFFFFF`, and PINE on localhost port `28011`; `mapa.txt` derives `gp = 0x003FECF0` from the `SLUS_213.04` startup code. This is valuable prior work, while game-facing labels remain hypotheses until independently checked against the executable and runtime.

The README references `ramap.py`, but that script is absent from the supplied folder. The address maps, savestates, and remaining scripts are still available. This project now has a local read-only PINE RAM capturer at `decomp/tools/pine_dump_ee_ram.py`; it writes only to ignored `local-data/` and requires PCSX2 to be paused before it captures.

Keep the source workspace external. Do not bulk-copy savestates, `.bin` captures, dumps, screenshots/video, or any other game-derived material into this repository.

## Local reference image

Owner-provided image: a local file outside the repository (`tools/setup.py --iso <path to your ISO>`).

The image must remain local and must never be committed or copied into the project. Future extraction tools should read it through local configuration and produce deterministic manifests; extracted game bytes should remain outside Git.
