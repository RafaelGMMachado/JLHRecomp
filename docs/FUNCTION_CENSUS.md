# Censo de funções

- `.text`: `0x00100000..0x0039FFD8` (fim exclusivo).
- Funções no splat: 10024; lacunas: 4770.
- Status: c 4378 funções / 179352 bytes; asm 5646 funções / 2551892 bytes.
- Origens por funções/bytes: game 8812 (2414504 bytes); sdk 406 (50264 bytes); cxx_runtime 162 (20012 bytes); libc 166 (81784 bytes); middleware 207 (110688 bytes); unknown 271 (53992 bytes).
- Fronteiras coincidentes com Ghidra: 8423; somente splat: 1601; somente Ghidra: 0.
- `func_` e `thunk_` são rótulos alternativos do splat; os conjuntos são comparados por endereço, não por nome.
- Lacunas são `padding` (o gate confere que os bytes são zero) ou `dead_code` (350 trechos, 3316 bytes): instruções órfãs entre funções, listadas em `docs/census/dead_code.tsv`.

As origens não cobertas por evidência registrada em `docs/census/regions.tsv` permanecem `unknown`.

## Reviewed ranges

| Interval (exclusive end) | Origin | Verifiable evidence |
|---|---|---|
| `0x00100000..0x0031BFB8` | game | game strings and wrapper Bink path `cdrom0:\GAME\CUTS\%s.BIK;1` |
| `0x0031BFB8..0x0031C208` | sdk | `_start`, initialization and syscall at `0x0031C200` |
| `0x0031C208..0x00327B28` | game | `BASLUS-21304`, `icon.sys`, `frontend.swb`, `GAME_DATA`; game ctors/dtors |
| `0x00327B28..0x00335578` | game / unknown | four game subranges reference Stats Screen/frontend strings; remaining Flash functions lack safe origin evidence |
| `0x00335578..0x00340258` | game | frontend and Stats Screen strings |
| `0x00340258..0x003446C0` | middleware | Seidel strings and closed calls around `0x00344540` |
| `0x003446C0..0x00344720` | game | `FUN_003446c0` references `ERROR: Vertices exceed maximum allowed` and calls `0x00344540` |
| `0x00344720..0x00349688` | cxx_runtime | global dtors/exit, libgcc soft-float, typeinfo/exceptions and unwind |
| `0x00349688..0x00355C70` | sdk | `ROMVER`, `sce*` symbols, syscall stubs and `PsIIlib*` tags |
| `0x00355C70..0x0036CA58` | middleware | RAD Bink messages; group closed by game wrapper/SDK calls |
| `0x0036CA58..0x0036CA68` | unknown | short function without its own evidence |
| `0x0036CA68..0x00380B78` | libc | libm/newlib messages, `C-SJIS`, NaN/printf and `ungetc error` |
| `0x00380B78..0x00380BA0` | unknown | two small functions without known callers |
| `0x00380BA0..0x0039FFD8` | game | game class typeinfo: `7Blocker`, `9ClothBase`, `6Effect`, `6FShape`, `10FTextField` |

The Seidel boundary was corrected: `FUN_003446c0` is a game wrapper, not part of the library. It references `D_003EF3D0` and calls `FUN_00344540`, delimiting the library at `0x003446C0`. Boundaries were checked against function starts and sizes in splat assembly. Four functions inside the Flash area were individually attributed to game through references to game screen strings; the rest remains `unknown`.

## Gap kinds: `padding` and `dead_code`

- `padding`: bytes between functions (or at the end of `.text`) that are all zero; `check_census.py` checks them against the reference ELF.
- `dead_code`: real instructions between two functions that are not a function. Each range is listed in [`census/dead_code.tsv`](census/dead_code.tsv) (start, size, note, TAB-separated) and `decomp/tools/census.py` reads that list on every regeneration, splitting the gap into `dead_code` and the surrounding `padding`. Do not edit `functions.json` by hand.
- Current entries: 70 orphan leftovers (1 to 13 instructions, 544 bytes) that splat had labelled `func_XXXXXXXX`. Each sits right after the previous function's `jr $ra` + delay slot (31 directly, 39 after one zero word of padding) and before an aligned function. None has a prologue or a `jr $ra`; mostly stray `addiu $sp` epilogue tails, a few lone stores or moves. No branch, jump, `jal`, local label or pointer in `decomp/asm/` or `decomp/asm/` targets any of their addresses, and the legacy build (`decomp/asm/ee/pre_entry`) already kept them as `unassigned_*` sections. In 15 cases the previous function already matches in C without these bytes, so the compiler does not emit them.
- In `decomp/asm/cod/000000.s` only their `nonmatching`/`glabel`/`endlabel` lines were removed. The instructions stay where they were, so `decomp/tools/relocatable_link.py` places them in the `.text.unassigned_*` gap section that follows the previous function, and the image bytes do not change.
- In `decomp/asm/cod/000000.s`, the instructions of every gap that holds a `dead_code` range (the fragment plus neighbouring padding nops: 245 words in 70 gaps) are written as `.word 0x... # off addr word mnemonic args`, the form splat itself uses for unknown instructions. Bytes are identical. Reason: `check_propagation` counts instruction lines from one `nonmatching` to the next (it ignores `endlabel`), so orphan lines in the usual `/* off addr word */ mnemonic` form were charged to the previous function and broke propagated twins (e.g. FUN_00108ad0: 10 vs 8). `decomp/tools/find_twins.py` now also stops at `endlabel`.
- `decomp/asm/` is no longer versioned: `tools/setup.py` regenerates it. spimdisasm starts a new function after every `jr $ra` + delay slot, and splat 0.50.1 has no per-address "not a function" option, so these edits are reapplied from address lists by `decomp/tools/splat_postprocess.py`: `decomp/config/text_word_ranges.txt` (ranges written as `.word`, labels removed) and `decomp/config/function_starts.txt` (starts that splat merges with the preceding dead code). A new `dead_code` entry needs a range there too; `tests/test_setup.py` checks that.
- Out of scope for now: a range that is the target of a branch from a neighbour that is still in assembly would be joined to that neighbour and recorded in `docs/matching/joined_fragments.tsv` (fragment, function, concrete proof); no such case was found among the 70, so that file does not exist yet.

## Known caveats (to refine later)

- "Flash" in this census means the SWF/ActionScript player used by the menus (`FInputScript`, `FDisplayList`, `FProgram`, `.swb` screens), not the playable character. Character code (`EffectFlashBlock`, `EffectFlashIdle`, ...) is `game`.
- The SWF player core `0x00327B28..0x00335578` is `unknown`: nothing in the code shows whether it was written by the game's developer or licensed (`middleware`). Revisit if an authorship marker turns up.
- The `game` range `0x00335578..0x00340258` still contains SWF-player helpers that only the player calls (around `0x0033B0D0..0x0033B7D0`, `0x0033CB80..0x0033D9D8` and `0x0033F6B0..0x00340238`). They should become `unknown` (or follow the player's origin) after a function-by-function call-graph pass. A few KB in total; it does not affect the build or matching.
- Library boundaries came from referenced strings and the `jal` call graph; uncalled functions inside a library range (likely callbacks) inherit the range's origin without their own evidence.
