# Project brief

## Goal

Reconstruct the USA PlayStation 2 version of Justice League Heroes from C and prove the rebuild byte-identical to the target executable(s). This is a matching decompilation project, not a native PC reimplementation.

## Confirmed reference facts

- Game: Justice League Heroes.
- Platform and region: PlayStation 2, USA.
- Serial documented in the existing mapping folder: `SLUS-21304`.
- RetroAchievements game ID: `21015`.
- A local ISO and an extensive memory-mapping workspace are available to the owner.
- Game-derived files are kept under Git-ignored `local-data/`; none are staged.

## Phase 0 decisions and evidence

- [x] Establish the exact target identity from the owner copy and record hashes/metadata without publishing game bytes.
- [x] Inventory the ISO9660 tree and locate the boot executable; additional module/load-boundary analysis remains open.
- [ ] Identify SDK/library signatures and ownership/access to any SDK artifacts needed for linking.
- [x] Keep the project local/private for now; no remote is configured. Choose a license and disclosure policy before any publication.
- [x] Adapt a ROM firewall for PS2 data and verify it against staged `.iso`, forbidden-directory, disguised-binary, and empty-index fixtures; representative ignore patterns also match.
- [x] Select local tools for deterministic extraction and disassembly; runtime observation and rebuilding remain open.
- [ ] Define the first byte-identical milestone and an independent way to check it.

## Exit gate for Phase 0

The target and module inventory are documented; the data firewall has been negatively tested; and the next phase has one command-level milestone that can prove deterministic extraction without staging extracted bytes.

## Methodology note

The BFM-decomp guide’s workflow is a helpful reference for gates, evidence, tool validation, and compiler investigation. Its kit is explicitly pinned to ProjectArchitect 2.0 and calibrated for PlayStation/PsyQ. This project targets PS2, so those materials must be adapted and every compiler, linker, module boundary, and SDK assumption must be proven for this game rather than inherited.

The current ProjectArchitect repository describes version 3.0 as a Claude Code terminal workflow. The BFM kit refuses other versions, so it should not be run unchanged here. For now, this repository keeps its own Phase 0 record and target-specific gates.

## Firewall validation

Validated on 2026-12-04 using disposable Git repositories; no fixture was kept and the project index was not modified. The current project files passed. The auditor rejected an empty index, a staged `.iso`, a staged file under `game-derived/`, and binary bytes staged under a harmless `.dat` suffix. `git check-ignore` also matched six representative paths: `.iso`, the extensionless boot executable, `SYSTEM.CNF`, `local-data/`, `game-derived/`, and `.lmp`.

The auditor checks the Git index, not arbitrary untracked files. It catches paths, configured extensions, and non-text blobs; game data deliberately encoded as text could evade it, so provenance review still matters. CI has not been added yet.

## Phase 1 extraction

`tools/asset-extractor/extract_iso_tree.py` verified the reference ISO hash, extracted the ISO9660 tree into `local-data/`, and emitted a deterministic manifest. Two complete runs produced byte-identical manifests covering 860 files and 2,531,948,697 bytes. Windows `tar.exe` independently extracted the boot executable and `SYSTEM.CNF`; both SHA-256 values matched the manifest. The executable hash is `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`. All extracted material remains ignored by Git.

