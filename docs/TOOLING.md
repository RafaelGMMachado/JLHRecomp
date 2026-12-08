# Ferramentas e próximos passos

## Organização do trabalho

ProjectArchitect é opcional: ajuda a conduzir fases e preservar decisões, mas não descompila executáveis. O repositório upstream descreve o PA3 como fluxo para Claude Code no terminal. Este projeto mantém seu plano em `docs/PHASE_PLAN.md`; não precisamos do PA3 para começar.

## Análise e correspondência

### Ghidra + Emotion Engine: Reloaded — instalado e usado

Instalação portátil em `<tools>`:

- Ghidra `12.1.4`, verificado pelo SHA-256 oficial `ddac49f903da9d5bac833e5cc79395098b9c33cfd3279be5f31bd00387d2d4db`.
- Emotion Engine: Reloaded `v2.1.38`, pacote para Ghidra 12.1.4, verificado pelo SHA-256 `e389ff3e921d9f7d4db2ece9906f808545ce4ff519d9e25a019b72ea509f240b`.
- Eclipse Temurin JDK `21.0.13.1+2`, verificado pelo SHA-256 `bbebea1469996b276683c9299c227b294f85c847039c82633218186a4ad4fbf2`.
- Preferências Ghidra ficam em `<tools>\ghidra-user`; nada foi instalado no perfil global do Windows.

O ELF foi importado como `r5900:LE:32:default`. O projeto Ghidra fica em `local-data/ghidra-projects/JLH_PS2_USA_R5900` (ignorado pelo Git). O relatório local fica em `local-data/ghidra-analysis-summary.txt`; o log da análise inicial fica em `local-data/ghidra-analysis.log`.

A extensão trata instruções do Emotion Engine, incluindo MMI/VU0 macro e referências R5900. O cabeçalho ELF declara MIPS genérico, então selecionar explicitamente o perfil R5900 é importante. A extensão só recupera nomes/tipos STABS quando há `.mdebug`; este ELF não tem essa seção.

Referências: [Ghidra](https://github.com/NationalSecurityAgency/ghidra), [Emotion Engine: Reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded), [exemplo de perfil R5900](https://github.com/notmanrivera/ruleofrose-decomp).

### PCSX2 + PINE — oráculo de execução

Usar o PCSX2 que o responsável já tem para comparar memória e comportamento em execução. O mapeamento de RetroAchievements fornece hipóteses e endereços úteis; cada hipótese usada na reconstrução precisa de confirmação independente. O PINE do PCSX2 oferece interface para leitura de memória.

`decomp/tools/pine_dump_ee_ram.py` captura os 32 MiB de EE apenas com emulação pausada e grava em `local-data/`. A captura `local-data/runtime/e1l1a-paused-01-widescreen.bin` confirmou o executável principal em `0x00100000`. Os nove bytes diferentes em `.text` coincidem exatamente com as cinco palavras gravadas pelo patch widescreen 16:9 do PCSX2 para CRC `C33CA288`; ao repor em uma cópia os valores originais dessas cinco palavras, `.text` fica byte a byte igual ao ELF (`2.752.472 / 2.752.472` bytes). O snapshot original continua preservado e o patcher agora registra CRC e estado das palavras de widescreen em novas capturas.

Referência: [implementação PINE do PCSX2](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/PINE.cpp).

### Toolchain PS2 — disponível para análise inicial

O pacote pré-compilado PS2DEV `v2.0.0` está instalado em `<tools>\ps2dev`; o SHA-256 do arquivo baixado foi conferido com o digest do release oficial. Os executáveis Windows são x86 de 32 bits. O runtime MINGW32 necessário foi isolado em `<tools>\runtime32`, com DLLs MINGW32 de zstd, iconv, libgcc e winpthreads. As versões instaladas iniciam: EE GNU assembler 2.45.1 e GCC 15.2.0. O assembler IOP também está presente.

Para preparar o ambiente no PowerShell a partir da raiz do repositório, execute `. .\tools\ps2dev-env.ps1`. Isso configura `PS2DEV`, `PS2SDK`, `GSKIT` e o `PATH` só para o processo atual; não altera configurações globais do Windows. Os prefixos do alvo EE são `mips64r5900el-ps2-elf-` e do IOP `mipsel-none-elf-`.

Essa toolchain moderna serve para inspeção e probes, mas não prova que seu assembler/linker reproduzam os bytes do jogo comercial. O matching precisa de probes e comparação byte a byte. Ainda devemos identificar a toolchain original pela evidência do ELF. Os módulos IOP pertencem a uma cadeia separada do executável EE.

Referências: [toolchain PS2DEV e pacotes Windows](https://github.com/ps2dev/ps2dev), [CI oficial com MSYS2 MINGW32](https://github.com/ps2dev/ps2dev/blob/master/.github/workflows/compilation.yml), [prefixos EE/IOP no Makefile de exemplo do PS2SDK](https://github.com/ps2dev/ps2sdk/blob/master/samples/Makefile.pref_sample).

### m2c — rascunho de C a partir de assembly

Candidato a gerar scaffolds para funções MIPS. É apoio ao trabalho manual; confirmar compatibilidade com as instruções R5900 antes de adotá-lo e nunca contar uma função como correspondente sem o byte gate.

Contexto de assinaturas: `decomp/include/known_functions.h` reúne as assinaturas das funções já casadas (para o `--context` do m2c); regenere com `python decomp/tools/known_prototypes.py` (`--check` confere se está em dia) e o kit o passa ao m2c. O cabeçalho não entra no build. Ele também declara os dados (`D_`) e a `struct Actor`; origem e precedência em [docs/ram](ram/README.md).

Referência: [m2c](https://github.com/matt-kempster/m2c).

### objdiff — diferenças entre objetos

Pode ajudar depois de separar os objetos relocáveis: declara suporte a MIPS/PS2 e compara funções e dados em arquivos `.o`. Não substitui o comparador do ELF completo.

Referência: [objdiff](https://github.com/encounter/objdiff).

## Ferramentas que não são o byte-match

- `ps2toolchain-ee` é uma toolchain moderna para homebrew. Não presumir que ela gera os bytes deste jogo comercial; a toolchain de matching será identificada pelas evidências do ELF e por probes.
- `PS2Recomp` gera C++ para executar o jogo num runtime de PC. É relevante para um port nativo, não para reconstruir o ELF byte a byte.

Referências: [ps2toolchain-ee](https://github.com/ps2dev/ps2toolchain-ee), [PS2Recomp](https://github.com/ran-j/PS2Recomp).

## Próxima sequência

1. Inspecionar o código EE e separar rotinas reconhecidas de SDK do código ainda sem nome.
2. Entender `.vutext` e os overlays de DVP; o Ghidra avisou que esses overlays não têm mapeamento de bytes no endereço EE e não os associou a funções.
3. Mapear os módulos adicionais e decidir o que entra no primeiro byte gate.
4. Construir a extração determinística e o byte gate; depois identificar compilador, assembler e linker com probes.
