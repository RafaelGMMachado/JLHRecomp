# Target identity record

Read-only metadata inspection: 2026-12-04. The disc image itself remains outside this repository.

## Disc image

- Local path: outside the repository, chosen by each person (`tools/setup.py --iso <path>`)
- Size: `2,556,166,144` bytes
- SHA-256: `c264aa89d3681d0f7893d546d1a3c8d4d16078a268c8c5bab5b4ce47d4804a4d`
- ISO volume label: `JUSTICE_LEAGUE_HEROES`
- Boot config: `BOOT2 = cdrom0:\SLUS_213.04;1`, `VER = 1.02`, `VMODE = NTSC`

`VER = 1.02` is recorded exactly as it appears in `SYSTEM.CNF`; it is not treated as a verified game release number.

## Boot executable metadata

The boot path resolves to `/SLUS_213.04` (3,149,068 bytes). Its ELF header reports:

- ELF32, little-endian
- `ET_EXEC`, machine `MIPS`
- Entry address: `0x0031BFB8`
- One loadable segment, at `0x00100000`; file size 3,123,240 bytes and memory size 6,382,708 bytes

These facts identify the first candidate matching target. Phase 0 still needs to establish whether separately loaded modules also belong in the initial matching scope and to map SDK/library regions.

## Disc layout observed

The root contains `GAME/`, `SLUS_213.04`, and `SYSTEM.CNF`. Under `GAME/`, the inventory includes `0MOD/` with `.IRX` modules, `CUTS/` and `CUTS2/` with `.BIK` video files, and `DATA/` with many `.LMP`, `.GOB`, `.TEX`, and `.VAT` files. This is directory metadata only; no game payload was extracted into the project.

## Provenance and limits

The hash identifies this exact local image. The boot configuration and ELF header identify its boot executable. They do not by themselves prove the compiler, link map, SDK version, or that the entire disc can be rebuilt byte-identically. Those claims need independent evidence in later phases.

## Extração local do ELF de boot

`tools/asset-extractor/extract_boot_elf.py` lê a imagem cuja SHA-256 está fixada no script, localiza o arquivo indicado por `SYSTEM.CNF`, confere que é ELF32 little-endian e o grava em `local-data/target/SLUS_213.04`. O manifesto e o ELF ficam ignorados pelo Git.

- SHA-256 do ELF extraído: `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`
- Manifesto local: `local-data/target/boot-manifest.json`
- Ferramenta reexecutável: `tools/asset-extractor/extract_boot_elf.py`

A extração foi executada com a ISO local; a saída foi conferida e ambos os arquivos locais foram confirmados como ignorados pelo Git.

## Primeira análise estática

A análise headless do Ghidra `12.1.4` com Emotion Engine: Reloaded foi concluída em `r5900:LE:32:default`. O ELF tem 27 seções, não tem `.mdebug` nem `SHT_SYMTAB`, e gerou 8.423 funções candidatas no bloco `.text`: 8.366 com nomes automáticos e 57 com outros nomes. Entre os últimos aparecem nomes de rotinas de sistema PS2 como `SetGsCrt`, `CreateThread` e `sceSifSetDma`; são candidatos identificados por análise/assinaturas, não símbolos de origem comprovados.

O log registra que os blocos `.DVP.overlay.*` não foram mapeados automaticamente. `.vutext` está presente no ELF mas não aparece com funções EE no resumo. Esses dados ainda precisam de análise própria; não são considerados correspondências concluídas.

Relatório local, ignorado pelo Git: `local-data/ghidra-analysis-summary.txt`. Script exportador versionável: `decomp/tools/ghidra_scripts/ExportAnalysisSummary.java`.
