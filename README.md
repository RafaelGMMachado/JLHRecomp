# Justice League Heroes Decompilation

Reconstruction of the PlayStation 2 edition of Justice League Heroes (USA, `SLUS-21304`) from C source, with a byte-identical rebuild of the boot executable `SLUS_213.04` as the proof of correctness.

## Aviso legal / Legal notice

- **Você precisa da sua própria cópia legal do jogo.** Este repositório **não contém dados do jogo**: nem ISO, nem executável, nem assets, nem a desmontagem. O assembly usado no build é gerado na sua máquina, a partir da sua cópia, por `tools/setup.py`.
- You need your own legally obtained copy of the game. This repository contains no game data; everything derived from the game is generated locally and ignored by Git.
- Projeto não oficial, sem vínculo com os detentores dos direitos do jogo, dos personagens ou da plataforma. Marcas citadas pertencem aos donos.
- Nenhum SDK da Sony nem material vazado é usado, e o compilador não é redistribuído.
- **Licença: MIT** ([`LICENSE`](LICENSE)), só para o código e a documentação do próprio projeto. Ela não concede nada sobre o jogo, os personagens ou outras propriedades dos detentores dos direitos, nem sobre o asm gerado da sua cópia e os builds feitos a partir dele: esses são só para uso próprio e não devem ser compartilhados. Os arquivos de terceiros em `third_party/newlib-1.8.2/` mantêm as licenças deles.
- License: MIT, for this project's own code and documentation only. It grants nothing for the game or any other property of its rights holders, nor for the assembly generated from your copy or builds made from it, which are for your own use and must not be shared.

## Status

- O build relocável reproduz o `SLUS_213.04` inteiro (SHA-256 `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`), com e sem as funções em C.
- Em C: 4.378 de 10.024 funções do censo (cerca de 7% dos bytes de código); o resto é montado do asm gerado. Números em `docs/census/functions.json`.
- O port para PC (`port/`) ainda não começou.

## Começando

O guia completo, com os requisitos, está em **[docs/SETUP.md](docs/SETUP.md)**. Em resumo (Windows):

```powershell
python tools/setup.py --iso "<caminho da sua ISO>"
decomp/tools/build_relocatable.ps1 -OutDir local-data/build/full
```

## Estrutura

```
decomp/        decomp byte a byte (o build continua dando o SHA-256 da referência)
  asm/         GERADO por tools/setup.py (ignorado pelo git); só ee/entry.ld é versionado
  src/         funções casadas em C + functions.tsv / propagation.tsv
  include/     macros e cabeçalhos do asm/C
  config/      yaml do splat, símbolos, listas de endereços, linker script
  toolchain/   provas do compilador, mapa de codegen, validação do permuter
  tools/       build, censo, diff, permuter, propagação (scripts do decomp)
port/          port nativo para PC (game, platform, graphics, audio, input, filesystem) — depois do decomp
tools/         setup.py, check_fresh_clone.py, asset-extractor/, asset-converter/, rom firewall
third_party/   código público de terceiros usado pelo build (ver abaixo)
tests/  docs/  CMakeLists.txt (só port e ferramentas de assets; o decomp usa decomp/tools/*.ps1)
local-data/    só na sua máquina: ELF, builds, cache, configuração local (ignorado pelo git)
```

## Core rule

A function or binary is considered matched only when the project’s own reproducible build and byte gate prove it. Guessed names, types, compiler flags, and address interpretations stay hypotheses until supported by evidence.

## Antes de publicar ou enviar mudanças

`python tools/audit_rom_firewall.py` audita o índice do git: reprova imagens e capturas do jogo, qualquer `.s` em `decomp/asm/`, blocos longos de `.word`/`.byte`, listagens de desmontagem e caminhos absolutos de máquina. `python tools/check_fresh_clone.py --elf <SLUS_213.04>` prova que um clone novo reconstrói o executável.

## Third-party code and license

This project's own code is under the MIT License ([`LICENSE`](LICENSE)); see the legal notice above for what it does not cover.

`third_party/newlib-1.8.2/` holds unedited files from the official newlib 1.8.2 tarball (the game's libc), only those the build needs. They keep their own copyright notices and are distributed under the terms in `third_party/newlib-1.8.2/COPYING.NEWLIB`; origin, SHA-256 and file list are in its `ORIGIN.md`. `third_party/newlib-1.8.2-shim/` has this project's minimal replacements for the GCC headers the compiler package does not ship. No Sony SDK or leaked material is used. A `functions.tsv` row with source `file.c::symbol` builds one function out of such a file; `python decomp/tools/match_newlib.py --newlib <tarball>/newlib --elf <reference> --work <dir>` reports which ones match (`--apply` promotes them).

## Documentação

- [Preparação e build](docs/SETUP.md)
- [Project brief and Phase 0 decisions](docs/PROJECT_BRIEF.md)
- [Phase ladder](docs/PHASE_PLAN.md)
- [External references and data boundaries](docs/REFERENCE_DATA.md)
- [Target identity](docs/TARGET_IDENTITY.md)
- [Static executable/module census](docs/MODULE_CENSUS.md)
- [Initial EE entry analysis](docs/EE_ENTRY_ANALYSIS.md)
- [Ferramentas para análise PS2 e resultado inicial do Ghidra](docs/TOOLING.md)

The BFM-decomp kit is a useful methodological reference, but its installer is pinned to ProjectArchitect 2.0 and its content is calibrated for the PS1/PsyQ generation; this PS2 project uses its own target-specific intake and toolchain evidence.

## Adding a function in C

Each C candidate belongs in `decomp/src/<function>.c` and gets one row in `decomp/src/functions.tsv` with its symbol, start address, exclusive end address, and source filename. Keep global and function references symbolic (`D_xxxxxxxx` / `FUN_xxxxxxxx`); do not hard-code relocated addresses. A function is eligible only after its compiled size matches the assembly range and the instruction diff has been reviewed. Then update its census status to `c` by regenerating `docs/census/functions.json` with `python decomp/tools/census.py` and run the independent census gate documented in `docs/PHASE_PLAN.md`.

The relocatable build reads `decomp/src/functions.tsv` and replaces each listed assembly function at its original ordered input section. It compiles with the pinned SN ee-gcc 2.95.3-136 (`-Os -G8`, defined once as `PINNED_FLAGS` in `decomp/tools/probe_compile.py`; it was `-O2 -G8` until 2026-12-07) and ps2eeas 1.8.19 plus the short-loop rule. Per-function exceptions go in `decomp/config/function_flags.tsv` (TAB columns: function, flags), honoured by the build, `probe_compile.py --function`, `diff_function.py` and `permute.py`; `-AsmOnly` provides the all-assembly control build (`decomp/tools/build_ee_entry.ps1` runs it and compares the whole ELF with the reference). Before adding a row, run `python decomp/tools/diff_function.py FUN_xxxxxxxx decomp/src/FUN_xxxxxxxx.c`; the build rejects size mismatches, non-empty data sections and functions that use `jtbl_` jump tables. Run both build modes and the strict shift gates after updates.

#### C object cache and parallel compilation

The C step does not depend on `-Shift`, so every build compiles the same objects. `decomp/tools/relocatable_c.py` therefore keeps a content-addressed cache of the final `.o` plus the intermediate `.s` files, and compiles cache misses in parallel (the output order of objects, `000000.candidates.s` and the link list is unchanged; with several failures the reported error is the first one in `functions.tsv` order).

- `-CCache <dir>`: cache directory. Default: `$env:JLH_C_CACHE`, else `$env:ORQ_MAIN_REPO\local-data\cache\c-objects` (shared by task worktrees), else `<repo>\local-data\cache\c-objects`.
- `-NoCCache`: ignore the cache (always recompile).
- `-CJobs N`: parallel compilations (default `min(8, CPUs)`; `--jobs` in `relocatable_c.py`, `--cache-dir` for the directory).
- Key = SHA-256 of: function name, start and end, source bytes (plus quoted `#include`d files), compiler id, the flags of that function (pinned `-Os -G8` or its exception), hashes of the driver, `cc1*` binaries and assembler, and of `relocatable_c.py` + `probe_compile.py` + `jump_tables.py` (editing any of these tools invalidates the whole cache). Functions with jump tables also key on the game's table entries.
- Entries are single files written to a unique temp name and moved with `os.replace`, with an internal SHA-256; a truncated or corrupted entry counts as a miss. On a hit the size/own-data checks are repeated; the game's `jtbl_` tables are analysed before the cache is consulted (jump-table limits: `docs/matching/README.md`).
- The step prints hits, misses and elapsed time. Measured with 2,511 C functions (12-core machine, 8 jobs): before, ~11–12 min per build; cold cache ~50 s; warm cache 2–6 s. A whole build with C now takes ~65 s cold and ~20 s warm (was ~7–11 min; about 6.8 min of that was a per-function regex search of the 44 MB assembly for `jtbl_`, now a single index pass).

### Codegen map and permuter

- [Codegen map](docs/CODEGEN_MAP.md): compiler/assembler behaviors proven byte for byte with game functions ("to get X, write Y"), each with a matching source and a non-matching contrast under `decomp/toolchain/codegen/`. Read it before matching a function by hand; for example, `%gp_rel` outside delay slots needs an early `asm(".extern D_x, 4");`.
- Compiler flags: `-Os -G8` is pinned; `probe_compile.py` falls back to `-O2 -G8` for a function without an exception, and `decomp/tools/function_flags.py add|remove|check` maintains the per-function exceptions in `decomp/config/function_flags.tsv`. `decomp/tools/flag_survey.py` regenerates the [flag map](docs/matching/FLAG_SURVEY.md).
- [Permuter](docs/PERMUTER.md): `python decomp/tools/permute.py FUN_xxxxxxxx --start-source near.c --elf <reference ELF> --run --minutes 30` prepares `local-data/build/permuter/<function>/` and runs decomp-permuter on Windows with the pinned toolchain.

### Propagating a matched function

After a root function is listed in `decomp/src/functions.tsv` and its C source has passed `diff_function.py`, refresh the twin catalogue with `python decomp/tools/find_twins.py`. Preview the family with `python decomp/tools/propagate.py FUN_xxxxxxxx --all --dry-run`, or select specific members with `--dest FUN_... FUN_...`. Apply with `--all` or `--dest ...`; the tool derives the symbol renames from splat assembly, writes mechanically renamed C sources, updates `functions.tsv` and `propagation.tsv`, and regenerates the census. It refuses destinations already in C, inconsistent/non-injective renames, jump tables, and functions outside the root's twin family. Verify the result with the independent `check_propagation.py` gate and the normal/AsmOnly SHA builds.
