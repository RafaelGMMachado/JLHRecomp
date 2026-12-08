# Preparação: do clone ao `SLUS_213.04` idêntico

Você precisa da **sua própria cópia legal** de Justice League Heroes para PlayStation 2, versão USA (`SLUS-21304`). O repositório não contém dados do jogo e nada aqui baixa o jogo.

## 1. Requisitos

O build é feito em **Windows** (PowerShell 5.1 ou mais novo).

| O quê | Versão | Para quê |
|---|---|---|
| Git | qualquer recente | clonar; os gates auditam o índice |
| Python | 3.11 (a testada), no PATH como `python` | todos os scripts (só biblioteca padrão) |
| splat + dependências | [`decomp/tools/requirements-splat.txt`](../decomp/tools/requirements-splat.txt) | gerar o asm a partir da sua cópia |
| PS2DEV (pacote Windows) | `v2.0.0` | assembler, linker, `objcopy`, `nm` |
| DLLs MINGW32 | zstd, iconv, libgcc, winpthreads | os executáveis do PS2DEV são de 32 bits |
| SN ProDG `ee-gcc` | `2.95.3-136` (cc1) **e** `2.95.2-273a` (assembler ps2eeas 1.8.19) | compilar as funções em C |
| zig | no PATH | só o portão de portabilidade (`decomp/tools/check_portability.py`) |
| WSL | opcional | só para experimentar os `ee-gcc` Linux da Sony; o build não usa |

Opcionais para casar funções: decomp-permuter ([PERMUTER.md](PERMUTER.md)), m2c, Ghidra ([TOOLING.md](TOOLING.md)).

## 2. Raiz das ferramentas

Todos os scripts procuram as ferramentas numa raiz só (`<tools>`), nesta ordem:

1. variável de ambiente `JLH_TOOLS`;
2. `tools_root` em `local-data/setup.json` (gravado por `python tools/setup.py --tools <pasta>`);
3. padrão: `\Tools\JusticeLeagueHeroes` na unidade onde está o repositório.

Layout esperado:

```
<tools>/
  ps2dev/              pacote PS2DEV (ee/bin/mips64r5900el-ps2-elf-as.exe, ...)
  runtime32/           DLLs MINGW32 usadas pelo PS2DEV
  compilers/
    ee-gcc2.95.3-136/      bin/ee-gcc.exe, lib/gcc-lib/ee/2.95.3/cc1.exe
    ee-gcc2.95.2-273a/     bin/ee-gcc.exe, lib/.../ps2eeas.exe
  splat-venv/          venv com o splat
```

### PS2DEV e DLLs

Baixe o pacote Windows nos [releases do PS2DEV](https://github.com/ps2dev/ps2dev/releases) e confira o SHA-256 com o publicado no release. As DLLs (`libzstd.dll`, `libiconv-2.dll`, `libcharset-1.dll`, `libgcc_s_dw2-1.dll`, `libwinpthread-1.dll`) vêm dos pacotes `mingw32` do [MSYS2](https://packages.msys2.org/).

### Compilador SN

O projeto **não distribui** o compilador. A comunidade de decompilação publica os pacotes Windows usados pelo decomp.me nos releases de [`decompme/compilers`](https://github.com/decompme/compilers/releases): baixe `ee-gcc2.95.3-136` e `ee-gcc2.95.2-273a` e extraia cada um em `<tools>/compilers/<nome>/`. Verifique por conta própria se você pode usá-los onde mora.

### splat

```powershell
python -m venv <tools>\splat-venv
<tools>\splat-venv\Scripts\python.exe -m pip install -r decomp\tools\requirements-splat.txt
```

Outro Python serve se for indicado com `--splat-python <python.exe>` (guardado em `local-data/setup.json`) ou `JLH_SPLAT_PYTHON`. As versões de splat64, spimdisasm e rabbitizer são conferidas: outra versão geraria outro asm. A revisão das dependências está em [DEPENDENCY_REVIEW.md](DEPENDENCY_REVIEW.md).

## 3. Preparar o repositório

```powershell
python tools/setup.py --iso "<caminho da sua ISO>"
# ou, se você já tem o executável extraído:
python tools/setup.py --elf "<caminho do SLUS_213.04>"
```

O comando:

1. confere o SHA-256 (ISO `c264aa89d3681d0f7893d546d1a3c8d4d16078a268c8c5bab5b4ce47d4804a4d`; executável `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`) e para com uma mensagem clara se for outra região ou revisão;
2. grava o executável em `local-data/target/SLUS_213.04`;
3. guarda os caminhos escolhidos em `local-data/setup.json`;
4. gera `decomp/asm/cod/`, `decomp/asm/data/cod/` e `decomp/asm/ee/elf_container.s` (cerca de 1 minuto).

Rodar de novo não refaz o que está em dia. `python tools/setup.py --check` só confere (código 1 se algo mudou). Os scripts de build chamam `setup.py --ensure`, que gera o que faltar ou o que ficou velho depois de uma mudança nas configurações; um asm editado à mão para um experimento é mantido com um aviso (rode `setup.py` para restaurar).

## 4. Build e prova

```powershell
decomp/tools/build_relocatable.ps1 -OutDir local-data/build/full             # com as funções em C
decomp/tools/build_relocatable.ps1 -OutDir local-data/build/asm -AsmOnly     # controle só em asm
decomp/tools/build_ee_entry.ps1                                              # -AsmOnly + comparação byte a byte
Get-FileHash local-data/build/full/SLUS_213.04 -Algorithm SHA256
```

O SHA-256 tem que ser `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`.

Testes e portões:

```powershell
python -X utf8 -m unittest discover -s tests
python tools/audit_rom_firewall.py
python decomp/tools/check_portability.py
python tools/check_fresh_clone.py --elf local-data/target/SLUS_213.04
```

## Como o asm é gerado

`tools/setup.py` roda o splat (`decomp/config/slus_213.04.yaml`) numa pasta de trabalho em `local-data/`, sem tocar em arquivo versionado, e aplica dois ajustes descritos só por endereços:

- `decomp/config/function_starts.txt`: inícios de função que o splat funde com o código morto anterior;
- `decomp/config/text_word_ranges.txt`: faixas de código morto (e preenchimento vizinho) escritas como `.word`, sem rótulo de função.

Código morto novo em `docs/census/dead_code.tsv` precisa também de uma faixa em `text_word_ranges.txt`. A área VU (`29FFE0.s`) e o contêiner ELF (`elf_container.s`) são lidos direto do seu executável.

## Problemas comuns

- `SHA-256 ... não confere`: a cópia não é a USA `SLUS-21304` ou a imagem foi modificada.
- `splat nas versões fixadas não encontrado`: crie o venv da seção 2.
- `PS2DEV não encontrado` / `toolchain fixado ... não encontrada`: defina `JLH_TOOLS` e confira o layout.
- Política de execução do PowerShell: use `powershell -ExecutionPolicy Bypass -File <script>`.
