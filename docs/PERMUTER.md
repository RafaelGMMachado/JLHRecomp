# Permuter (Fase 7)

O [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) gera variações aleatórias de um C que está perto de casar. Ele compila cada variação e mede a distância até o asm alvo. Aqui ele roda no Windows com o mesmo toolchain fixado do build, **sem modificar o permuter**.

## Ferramentas (fora do repositório)

| Item | Caminho |
|---|---|
| decomp-permuter | `<tools>\decomp-permuter` |
| Python do permuter (pycparser, toml, Levenshtein) | `<tools>\permuter-venv\Scripts\python.exe` |
| objdump/as do PS2DEV | `<tools>\ps2dev\ee\bin\mips64r5900el-ps2-elf-*` (+ DLLs em `runtime32`) |
| compilador | `<tools>\compilers\ee-gcc2.95.3-136` (cc1, `cpp.exe`) e ps2eeas 1.8.19 |
| bash | Git for Windows (`C:\Program Files\Git\usr\bin\bash.exe`) |

## Preparar e rodar

```
python decomp/tools/permute.py FUN_xxxxxxxx --start-source meu.c --elf <ELF de referência> --run --minutes 30
```

Sem `--run`, o script só prepara o diretório. Sem `--start-source`, usa `decomp/src/<função>.c` ou `decomp/toolchain/permuter/<função>/initial.c`.

O script cria `local-data/build/permuter/<função>/`, fora do git; `--workdir` muda o local. O diretório recebe:

- `base.c`: cópia do ponto de partida. O permuter pré-processa com `cpp -P -nostdinc`, então o arquivo não pode ter `#include`. O pycparser também precisa entender o C: evite extensões GNU como `asm()` de topo. Para funções que precisam de `asm(".extern ...")` (veja `gp-extern-first` no [mapa de codegen](CODEGEN_MAP.md)), permute uma versão sem essas linhas e acrescente-as depois.
- `target.o`: o bloco da função em `decomp/asm/cod/000000.s`, sem os comentários `/* ... */` e sem a macro `nonmatching`. É montado pelo GAS do PS2DEV (`-march=r5900 -mabi=eabi -EL -I decomp/include`), como no build relocável. Com `--elf`, os bytes do objeto são comparados com o ELF de referência, com os campos de relocação mascarados; a preparação falha se diferirem. O script recusa funções com `jtbl_`.
- `compile.sh`: o permuter executa `bash compile.sh <c> -o <o>`. O script só repassa para `decomp/tools/permuter_compile.py`, que segue o mesmo caminho do `decomp/tools/probe_compile.py` e do build:

  ```
  cc1 2.95.3-136 (-Os -G8) -> loop6 -> ps2eeas 1.8.19
  ```

  A flag vem de `PINNED_FLAGS` no `probe_compile.py` (era `-O2 -G8` até 07/12; as execuções de validação abaixo usaram `-O2`). Se a função tiver exceção em `decomp/config/function_flags.tsv`, o `permute.py` a grava no `compile.sh` (`--flags`).

  O permuter exige `bash` mesmo no Windows; o do Git for Windows serve. Por isso a escolha foi um `compile.sh` mínimo que chama um wrapper em Python, e não um `.bat`.
- `settings.toml`: `func_name`, `compiler_type = "gcc"` (pesos de randomização para gcc) e `objdump_command` com o objdump do PS2DEV e `-drz`. O padrão do permuter para MIPS (`-m mips:4300`) decodificaria `lq`/`sq` do R5900 de forma errada; sem `-m`, o objdump usa as flags do ELF (r5900).

Com `--run`, `decomp/tools/permute.py` executa:

```
permuter-venv\Scripts\python.exe decomp-permuter\permuter.py <dir> --stop-on-zero
```

O `PATH` é ajustado para o bash do Git, o `cpp.exe` do próprio pacote 2.95.3-136 (o permuter chama `cpp` pelo nome), os binutils do PS2DEV e as DLLs MINGW32 deles.

Detalhes da execução:

- **Uma thread.** O multiprocessing do permuter não funciona no Windows (o próprio código avisa), então não passe `-j`.
- **Tempo limitado.** `--minutes` (padrão 30) mata o processo ao estourar o limite.
- **`permuter.log`.** Fica no diretório de trabalho e guarda a função, a faixa, a conferência do alvo, o comando, a pontuação inicial (`base score = N`), cada melhora, a última linha de progresso (`iteration N, E errors, score = S`), o tempo e a melhor pontuação.
- **`found.c`.** É a melhor saída (`output-<pontuação>-<n>/source.c`). O código de saída é 0 só se a pontuação chegou a 0.

Argumentos extras vão para o permuter com `--permuter-arg`, por exemplo `--permuter-arg=--show-errors`.

## Trazer o resultado para `decomp/src/`

1. Confirme com o toolchain fixado. Pontuação 0 no permuter significa objdump igual, mas a prova é a comparação byte a byte:

   ```
   python decomp/tools/probe_compile.py --source local-data/build/permuter/<f>/found.c --function <f> --start 0x... --end 0x... --elf <ELF> --workdir local-data/build/probe-<f>
   ```

2. Limpe só o que for cosmético: nomes (`new_var`), parênteses, `(*p).x` → `p->x`. Recompile depois de cada limpeza; se deixar de casar, a mudança não era cosmética e vale registrá-la no mapa de codegen.
3. Copie para `decomp/src/<f>.c`, acrescente a linha em `decomp/src/functions.tsv` e rode `python decomp/tools/diff_function.py <f> decomp/src/<f>.c`.
4. Se a função tiver gêmeas (`docs/census/twins.json`), rode `python decomp/tools/propagate.py <f> --all`. Isso regenera o censo.
5. Rode os gates: build normal e `-AsmOnly`, censo, propagação e deslocamentos (veja `docs/PHASE_PLAN.md`).
6. Para registrar uma validação, versione `decomp/toolchain/permuter/<f>/initial.c` (o `base.c`), `found.c` e `permuter.log`, e acrescente a linha em `decomp/toolchain/permuter/validation.tsv`. O gate é `check_codegen.py --permuter decomp/toolchain/permuter/validation.tsv --min-permuter 2`.

## Validação

Execuções de 2026-12-05 (`decomp/toolchain/permuter/validation.tsv`):

| Função | Ponto de partida | Pontuação inicial | Diferenças iniciais (palavras) | Resultado | Iterações / tempo |
|---|---|---|---|---|---|
| `FUN_0016b408` (clamp de `short` em 15) | literal na comparação | 410 | 4 | 0: constante via variável `int` | 29 / 7,1 s |
| `FUN_001328d8` (construtor) | ponteiro da vtable calculado antes da chamada | 880 | 18 (18 vs 16 palavras) | 0: atribuição direta depois da chamada | 118 / 23,6 s |

O achado de `FUN_0016b408` é uma regra geral: virou a entrada `const-in-register` do mapa de codegen.

### Validações obsoletas com `-Os`

Três validações saíram do `validation.tsv` em 07/12, porque o `initial.c` já casa com a flag fixada. As pastas em `decomp/toolchain/permuter/` ficam como histórico.

| Função | Situação |
|---|---|
| `FUN_00109e68` | obsoleta com -Os (07/12): o ponto de partida também bate; era efeito do -O2 |
| `FUN_00139980` | obsoleta com -Os (07/12): o ponto de partida também bate; era efeito do -O2 (regra `vcall-dup-branch`) |
| `FUN_00147e10` | obsoleta com -Os (07/12): o ponto de partida também bate; era efeito do -O2 |

### Tentativas sem sucesso (registradas para a Fase 8)

`FUN_002bcdc0` (seleção por sentinela `0x7FFFFFFF`):

- O melhor C à mão calcula `p = &o->s1c` antes e testa `p->b != 0x7FFFFFFF` (pontuação 100, 4 palavras).
- O alvo tem um único `jr $ra`: o caminho direto faz `daddu $v0,$a1,$zero` e cai no retorno comum. O cc1 gera dois retornos, com o `move` no delay slot do primeiro `j $31`. As formas com variável de resultado viram `movz`/`movn`.
- Execuções, todas sem chegar a 0:

  | Ponto de partida | Pontuação inicial | Duração | Iterações | Melhor pontuação |
  |---|---|---|---|---|
  | 7 palavras | 615 | 15 min | 5.988 | 100 |
  | 5 palavras | 360 | 20 min | 7.586 | 100 |
  | 4 palavras | 100 | 25 min | 10.205 | nenhuma melhora |

`FUN_00243560` (laço de 6 escritas + `movz`):

- A segunda metade casa com `int three = 3` compartilhado.
- O permuter achou que `v = i;` dentro do laço impede a redução de força do índice; com o endereço escrito como `(o + v*8)->campo`, o C fica a 9 palavras.
- O que falta é a alocação do registro do `slt`. No jogo ele reusa `$v0` do endereço, então a store não pode ir para o delay slot, que recebe o `sll` do topo do laço.
- Execuções, sem chegar a 0:

  | Ponto de partida | Pontuação inicial | Duração | Iterações | Melhor pontuação |
  |---|---|---|---|---|
  | 9 palavras | 1220 | 25 min | 7.865 | 500 |
  | variante com endereçamento | 695 | 25 min | 9.514 | 135 |

- O candidato de 135 muda a semântica (`i = v * 8` dentro do laço) e foi descartado. A pontuação do permuter não verifica a semântica: revise sempre o `found.c`.
