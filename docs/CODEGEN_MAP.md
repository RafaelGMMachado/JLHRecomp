# Mapa de codegen (Fase 7)

> **C novo:** siga também [`PORTABILITY.md`](PORTABILITY.md) (`common.h`, `s64` em vez de `long`, structs compartilhadas) e rode `python decomp/tools/check_portability.py`.

Comportamentos do toolchain fixado — SN ee-gcc **2.95.3-136** `cc1`, `-Os -G8`, regra de laço curto `loop6`, SN **ps2eeas 1.8.19** — provados byte a byte com funções reais do `SLUS_213.04`.

> Flag fixada trocada para `-Os` em 07/12; as regras anteriores (levantadas com `-O2 -G8`) continuam valendo, salvo as cinco obsoletas abaixo. Todas as funções casadas casam com `-Os`, exceto quatro que seguem com `-O2 -G8` em [`decomp/config/function_flags.tsv`](../decomp/config/function_flags.tsv): `FUN_001abf10`, `FUN_001b33e8`, `FUN_001b3410` e `func_001B6B90` (esta casada pelo permuter ainda com `-O2`).
> Os 35 `match.c` casam com `-Os`, mas cinco `contrast.c` (`goto-loop`, `goto-loop-align`, `vcall-dup-branch`, `reuse-temp`, `temp-per-store`) também passam a casar: eram efeitos do `-O2`. Essas cinco regras estão **obsoletas**, saíram do `map.tsv` (restam 30 entradas) e ficam abaixo, com as pastas, só como histórico.

**Plano B e exceções.** A primeira tentativa é sempre `-Os -G8`. Com `--function` de uma função sem exceção e sem `--flags`, o `decomp/tools/probe_compile.py` tenta `-O2 -G8` (`FALLBACK_FLAGS`) só se a flag fixada não casar, e imprime `FLAGS_USADAS: <flags>` quando casa (`--no-fallback` desliga). O build não tem plano B: uma função que só casa com `-O2` precisa da exceção em `decomp/config/function_flags.tsv`.

```
python decomp/tools/function_flags.py add <função> "-O2 -G8"   # ou: remove <função>
python decomp/tools/function_flags.py check                    # reprova exceção desnecessária ou que não casa
python decomp/tools/diff_function.py <função> <fonte> --flags="-O2 -G8"
python decomp/tools/flag_survey.py                             # regrava docs/matching/flag_survey.tsv e FLAG_SURVEY.md
```

O [mapa das flags](matching/FLAG_SURVEY.md) não delimita arquivos compilados com `-O2` (nenhuma função em C é exclusiva de `-Os`), por isso as exceções continuam por função.

Cada entrada não obsoleta tem uma linha em [`decomp/toolchain/codegen/map.tsv`](../toolchain/codegen/map.tsv):

- `match.c` casa com a função do jogo;
- `contrast.c` é a variante "natural" que **não** casa e difere só no ponto descrito. Isso prova que esse ponto é o que decide. O contraste é `-` só quando não existe variante de fonte: escolha do cc1, regra do assembler.

Reproduza com o gate independente:

```
python <orchestrator>/tools/check_codegen.py --repo . --reference <ELF de referência> --map decomp/toolchain/codegen/map.tsv --min-map 10
```

Também com `python -m unittest tests.test_phase7`, que compara com o asm do splat sem ler o ELF.

Resultado em 2026-12-05: **13 de 13 entradas aprovadas**, 3 sem contraste. A Fase 8 (lote 1) acrescentou `goto-loop` e `if-return-movn`, os dois com contraste: 15 entradas. O lote `20261205-170009-001-fase8-001019f0` acrescentou `do-while-align` e `float-arg-order`, também com contraste: 17 entradas. O lote `20261205-170009-002-fase8-00139980` acrescentou `vcall-dup-branch` (achado do permuter), com contraste: 18 entradas. O lote `20261205-170009-003-fase8-00164e08` acrescentou `if-else-order`, com contraste: 19 entradas. O lote `20261206-015208-002-fase8-0018df00` acrescentou `reuse-temp` (achado do permuter) e `guard-return-first`, os dois com contraste: 21 entradas. O lote `20261206-015208-003-fase8-001aa260` acrescentou `ptr-arith-index` (achado do permuter), `or-of-flags`, `temp-per-store` (achado do permuter) e `ne-and-return`, todos com contraste: 25 entradas. O lote `20261206-154452-002-fase8-00278430` acrescentou `small-array-address` e `negative-slti`, com contraste: 27 entradas. O lote `20261207-035030-002-fase8-00144098` acrescentou `goto-loop-align` e `empty-do-barrier`, com contraste.
Resultado em 2026-12-05: **13 de 13 entradas aprovadas**, 3 sem contraste. A Fase 8 (lote 1) acrescentou `goto-loop` e `if-return-movn`, os dois com contraste: 15 entradas. O lote `20261205-170009-001-fase8-001019f0` acrescentou `do-while-align` e `float-arg-order`, também com contraste: 17 entradas. O lote `20261205-170009-002-fase8-00139980` acrescentou `vcall-dup-branch` (achado do permuter), com contraste: 18 entradas. O lote `20261205-170009-003-fase8-00164e08` acrescentou `if-else-order`, com contraste: 19 entradas. O lote `20261206-015208-002-fase8-0018df00` acrescentou `reuse-temp` (achado do permuter) e `guard-return-first`, os dois com contraste: 21 entradas. O lote `20261206-015208-003-fase8-001aa260` acrescentou `ptr-arith-index` (achado do permuter), `or-of-flags`, `temp-per-store` (achado do permuter) e `ne-and-return`, todos com contraste: 25 entradas. O lote `20261206-154452-002-fase8-00278430` acrescentou `small-array-address` e `negative-slti`, com contraste: 27 entradas. O lote `20261207-035030-001-fase8-001311a0` acrescentou `ctor-base-args`, com contraste.

## Bibliotecas com outro toolchain (0x0036CA68–0x00380B78)

Sondagens de 07/12; a libc foi promovida em seguida (a libm e a libgcc2 não).

| Faixa | Biblioteca | Toolchain | Situação |
|---|---|---|---|
| 0x0036CA68–0x003749A0 | libm (fdlibm) | Sony 2.9 `-O2` (binário Linux, WSL) | pendente |
| 0x003749A0–0x0037F1C0 | libc, fonte newlib 1.8.2 sem edição | SN 2.95.x `-O2 -G0` (`-Os` e `-G8` não casam) | 53 funções (10.708 bytes) em C; 52 em asm (`matching/skipped.tsv`, lote `newlib-1.8.2`) |
| 0x0037F1C0–0x00380B78 | libgcc2 | — | fora do escopo |

`mem*`/`str*` em 0x003749B0–0x00375878 usam MMI e ficam em asm. No build, uma linha de `functions.tsv` com fonte `arquivo.c::símbolo` usa `-O2 -G0` por padrão (regra por fonte de terceiros; `function_flags.tsv` pode excetuar) e os nomes do jogo vêm de `decomp/config/newlib_map.tsv` (`símbolo endereço nome`).

O que o fonte de terceiros exigiu para casar (detalhes em `decomp/tools/match_newlib.py` e `relocatable_c.py`):

- O driver SN predefine `__LONG_MAX__` (`long` de 64 bits), mas não `__INT_MAX__`: o build passa `-D__INT_MAX__=2147483647`. Não existe `__builtin_va_list`; o `va_list` é `char *` com espaços de 8 bytes (shim).
- `mallocr.c` é compilado uma vez por `-DDEFINE_*` (com `-DINTERNAL_NEWLIB`), como no Makefile do newlib; a variante usada fica em `function_flags.tsv`.
- Laço com `.p2align 3` faz o `ps2eeas` completar a seção até 8 bytes. Como o preenchimento já está no assembly do jogo, a seção do objeto é aparada ao tamanho da função (sem isso, a imagem cresce).
- O `splat` rotulou só `_ctype_ + 1` (`D_003F5A81`): o mapa usa `D_003F5A81-1`, e a soma com o deslocamento é resolvida antes do `ps2eeas`, que não aceita `rótulo-1+1` em `%hi`/`%lo`.
- Os `_xxx_r` de `reent` têm bytes iguais entre si; quem desempata é o destino do `jal`.

## Resumo

| id | Para obter | Escreva | Prova |
|---|---|---|---|
| `ra-sd-ld` | `sd $ra` / `ld $ra` | qualquer função não-folha; o cc1 2.95.3-136 decide | `FUN_00100608` |
| `loop6-padding` | `nop`s antes do desvio de um laço curto | nada no C; o build aplica a regra | `FUN_002fe240` |
| `sqrtf-name` | raiz quadrada: `sqrt.s` + `jal FUN_0036e610` para negativo | `sqrtf(x)`, declarada `extern f32 sqrtf(f32);` (nunca `FUN_0036e610` nem asm label); o build troca o alvo do `jal` | `FUN_00113170` |
| `fdiv-block-start` | 2 `nop`s antes de `div.s`/`sqrt.s` no começo de um bloco | nada no C; o build aplica a regra | `FUN_00109f40` |
| `move-daddu` | `daddu rd,rs,$zero` | cópia de variável; o ps2eeas codifica `move` assim | `FUN_001328d8` |
| `gp-extern-first` | `%gp_rel(...)($gp)` fora de delay slot | `asm(".extern D_x, <tamanho>");` antes da função | `FUN_001714e8` |
| `gp-delay-slot` | `lui`/`%lo` e `%gp_rel` só no delay slot | `extern` comum, **sem** `.extern` antecipado | `FUN_0019b7f0` |
| `int-param` | `beq $v0,$a0` sem extensão do argumento | parâmetro `int`, não `char` | `FUN_0019b7f0` |
| `plain-char-signed` | `lb` | `char` (tem sinal); `unsigned char` dá `lbu` | `FUN_0010a650` |
| `short-signed` | `lh` | `short`; `unsigned short` dá `lhu` | `FUN_0010a5e8` |
| `float-literal-f` | `lui $at` / `mtc1` / `mul.s` | literal `0.25f` | `FUN_0017ea30` |
| `mult-three-operand` | `mult rd,rs,rt` | `p + i` com elemento de 0x30 bytes, ou `i * 48` | `FUN_0017d7f0` |
| `ctor-returns-this` | `daddu $v0,$s0,$zero` antes do epílogo | construtor que devolve `self` | `FUN_001328d8` |
| `vtable-address` | `lui`/`addiu %lo(D_x)` para vtable | `extern char D_x[];` e `self->vt = D_x;` | `FUN_00326e38` |
| `const-in-register` | `addiu $v1,$zero,K` + `slt` reg-reg + `bnel` com a store no delay slot | `int max = K; if (*p > max) *p = max;` | `FUN_0016b408` (achado do permuter) |
| `goto-loop` | laço com `mult` e `lui`/`%lo` dentro do corpo, índice crescente comparado com `slt` | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: laço com `goto` (`if (n > 0) { L: ...; i++; if (i < n) goto L; }`) | `FUN_00100ef8` |
| `if-return-movn` | `addiu $a0,$zero,1` + `movn $a0,$zero,$v0` | `if (x) return 0; return 1;` (não `x == 0`) | `FUN_00100520` |
| `do-while-align` | `nop` antes da cabeça do laço (alinhada em 8) e contador crescente | `if (n > 0) do { ... } while (i < n);` | `func_00102B78` |
| `float-arg-order` | ordem dos `cvt.s.w` para `$f12`/`$f13` | protótipo com os `float` antes do `int` | `FUN_001034c0` |
| `vcall-dup-branch` | chamada virtual g++ com objeto em `$v1` e vtable/`fn` em `$v0` | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: `if (o->vt) return CALL; else return CALL;` com a mesma chamada nos dois ramos | `FUN_00139980` (achado do permuter) |
| `if-else-order` | `bnez` para o bloco de `x != 0`, com o bloco de `x == 0` logo depois do desvio | `if (!x) A; else B;` (o ramo que vem primeiro no jogo é o `then`) | `FUN_00169c58` |
| `reuse-temp` | uma única temporária (`$v1`) nas duas cópias de palavra | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: `int t = s->a; o->a = t; t = s->b; o->b = t;` | `FUN_001a7560` (achado do permuter) |
| `guard-return-first` | `beqz` para o `return 0` no fim, com o cálculo logo depois do desvio | `if (i >= 4) return 0; return base + i * K;` | `func_001A84C0` |
| `ptr-arith-index` | `mult`/`lui`/`%lo` com constante em `$v1` e endereço em `$v0` num acesso `tabela[i].campo` | `(D + i)->campo`, não `D[i].campo` | `FUN_001c02a8` (achado do permuter) |
| `or-of-flags` | dois desvios seguidos e `daddu $v0,$v1,$zero` no fim | `return A \|\| B;` | `FUN_001b3538` |
| `temp-per-store` | recarga de `o->q` sempre em `$v0` em cinco stores seguidos | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: `t = o->q; t->b = 0;` em dois dos cinco stores | `FUN_001df700` (achado do permuter) |
| `ne-and-return` | `addiu $v0,$zero,1` no delay slot do segundo `bne` | `if (b != 2 && b != 0x12) return 1; return 0;` | `func_001DDB80` |
| `small-array-address` | `lui`/`addiu`/`jr`/`nop` (16 bytes) num getter de endereço | `extern char D_x[8];` (tamanho conhecido ≤ 8), não `D_x[]` | `func_00278528` |
| `negative-slti` | `slti $v0,$v0,0` num teste de sinal de `short` | `if (x < 0) return 1; return 0;`, não `return x < 0;` | `FUN_00296c18` |
| `ptr-minmax-clamp` | valores de um clamp na pilha, `movz` escolhendo entre endereços | `min`/`max` inline que devolvem **ponteiro** | `FUN_001111e0` |
| `goto-loop-align` | `lui` da tabela antes de um `nop` e repetido no delay slot do desvio para trás | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: laço com `goto` + `do { } while (0);` vazio depois do rótulo | `FUN_00166640` |
| `empty-do-barrier` | cargas e stores de globais estritamente na ordem, só `$f0`/`$v0` | temporária reutilizada + `do { } while (0);` | `FUN_00166428` |

| `ctor-base-args` | `sq $s0` / `sq $s1` / `daddu $s0,$a0` no prólogo de um construtor | passe o 2º argumento também ao construtor base | `FUN_0013a220` |
| `volatile-store-order` | `sw` da vtable antes das cargas e contas seguintes | `*(char * volatile *)&o->vt = D_x;` | `FUN_001f32a0` |
| `inline-address-arg` | `addiu $a0,$sp,N` direto na 1ª chamada e registrador salvo só a partir da 2ª | inicialize o local por uma função `static inline` (construtor) | `FUN_001caf90` |

## Entradas

### `ra-sd-ld` — `$ra` salvo com `sd`/`ld`

- **Regra:** funções não-folha salvam `$ra` com `sd $ra,0($sp)` e restauram com `ld $ra,0($sp)`. Só o cc1 **2.95.3-136** faz isso. Os builds 2.95.2-273a/274 e 2.95.3-107/114 usam `sq`/`lq` (Fase 4).
- **Assembly:** `addiu $sp,$sp,-0x10` / `sd $ra,0x0($sp)` ... `ld $ra,0x0($sp)` / `jr $ra` / `addiu $sp,$sp,0x10`.
- **Prova:** `FUN_00100608`, o wrapper de inicialização estática `FUN_001005c0(1, 0xFFFF)`, propagado a 266 cópias.
- **Contraste:** `-` (é a escolha do cc1, não do C).

### `loop6-padding` — laços curtos completados até 6 instruções

- **Regra:** um laço com menos de 6 instruções, contando o desvio e o delay slot, recebe `nop`s logo antes do desvio. O assembler do jogo fazia isso. `decomp/tools/probe_compile.py` e o build emulam a regra antes do ps2eeas 1.8.19.
- **Assembly:** o laço `lw $v1,0($v1)` + `bnez` + delay slot de `FUN_002fe240` sai com 3 `nop`s antes do `bnez`.
- **Prova:** `FUN_002fe240`.
- **Contraste:** `-` (regra do assembler; o mesmo C sem a regra não casa, mas a diferença está no montador, não na fonte).

### `move-daddu` — cópia de registro

- **Regra:** o `move rd,rs` do cc1 vira `daddu rd,rs,$zero` no ps2eeas. O GAS moderno o codificaria como `or`. Não é preciso nada no C.
- **Assembly:** `daddu $s0,$a0,$zero` no delay slot do `jal`, e `daddu $v0,$s0,$zero` no retorno.
- **Prova:** `FUN_001328d8`.
- **Contraste:** `-`.

### `gp-extern-first` — `%gp_rel` exige `.extern` antes do uso

- **Fato observado:** o cc1 nunca escreve `%gp_rel`. Ele emite `lw $2,D_x`, `la $4,D_x` e `s.s $f0,D_x` como macros e põe a lista `.extern D_x,4` no **fim** do `.s`. O ps2eeas 1.8.19 é de passada única: em modo macro ele só usa `$gp` se o `.extern sym,tamanho` já foi visto. Sem isso, expande para `lui` + `%lo`. `-G 8` na linha do ps2eeas não muda nada; teste em `tests/test_phase7.py::test_early_extern_controls_gp_rel`.
- **Regra:** quando o jogo usa `%gp_rel` fora de delay slot, declare cada símbolo também com `asm(".extern D_x, <tamanho>");` no topo do arquivo, antes da função. O tamanho deve ser ≤ 8.
- **Assembly:** com o `.extern`, `addiu $a0,$gp,%gp_rel(D_003FAD78)` e `swc1 $f0,%gp_rel(D_003FAD7C)($gp)`. Sem ele, cada acesso vira `lui` + `%lo` e a função passa de 22 para 25 palavras.
- **Prova:** `FUN_001714e8`, o inicializador estático "constrói objeto + dois floats 48.0f/84.0f, ou destrói com 2". A família twin-0042 tem 18 cópias, propagadas.
- **Hipótese:** o jogo foi montado com um ps2eeas que via os `.extern` antes do uso: duas passadas, ou um driver que os antecipava. Confiança média. A Fase 4 já indicava um ps2eeas intermediário por causa da regra `loop6`.

### `gp-delay-slot` — `%gp_rel` só no delay slot

- **Fato observado:** dentro de `.set nomacro` (delay slot preenchido pelo cc1), o ps2eeas não pode expandir para duas instruções e usa `%gp_rel` mesmo sem `.extern`. Fora dele usa `lui`/`%lo`.
- **Regra:** se a mesma variável aparece com `lui`/`%lo` e com `%gp_rel` só no delay slot, **não** declare `.extern` antecipado.
- **Assembly:** `lui $v0,%hi(D_003FAFE2)` / `lb $v0,%lo(D_003FAFE2)($v0)` / `beq $v0,$a0,...` / `lbu $v1,%gp_rel(D_003FAFE2)($gp)` (delay slot) / `sb` com `lui $at` + `%lo`.
- **Prova:** `FUN_0019b7f0` (`if (D2 != a) { D3 = D2; D2 = a; }`).
- **Contraste:** o mesmo C com `asm(".extern ...")` dá 7 palavras, todas em `%gp_rel`; o jogo tem 10.

### `int-param` — argumento estreito declarado `int`

- **Regra:** quando o argumento é comparado direto (`beq $v0,$a0`) com um valor estendido, declare o parâmetro como `int`. O chamador já o estendeu.
- **Assembly:** com `char a`, o cc1 reestende `$a0` (`sll $a0,$a0,24` / `sra $a0,$a0,24`) antes da comparação, e a função passa de 10 para 11 palavras.
- **Prova:** `FUN_0019b7f0`.

### `plain-char-signed` — `char` tem sinal

- **Regra:** `char` simples tem sinal neste cc1 e é carregado com `lb`. `unsigned char` usa `lbu`.
- **Assembly:** `jr $ra` / `lb $v0,0xF1($a0)` no delay slot; o contraste troca por `lbu`.
- **Prova:** `FUN_0010a650` (getter de campo).

### `short-signed` — `short` / `unsigned short`

- **Regra:** `short` carrega com `lh`; `unsigned short` com `lhu`.
- **Assembly:** `jr $ra` / `lh $v0,0x64($a0)`; o contraste dá `lhu`.
- **Prova:** `FUN_0010a5e8`.

### `float-literal-f` — `float` na FPU só com literal `f`

- **Regra:** escreva os literais de ponto flutuante com sufixo `f`. A constante sai como `lui $at,<metade alta>` / `mtc1 $at,$f0` (+ `nop`) e a conta em `mul.s`. Com `0.25` (double), o cc1 promove para double e chama as rotinas de soft-float: 15 palavras em vez de 7, com `jal`.
- **Assembly:** `lui $at,(0x3E800000 >> 16)` / `mtc1 $at,$f0` / `nop` / `mul.s $f12,$f12,$f0` / `swc1 $f12,%gp_rel(...)($gp)` ×2.
- **Prova:** `FUN_0017ea30`. As stores usam `%gp_rel` fora do delay slot, então usam também `gp-extern-first`.

### `mult-three-operand` — multiplicação por constante

- **Regra:** o índice de um elemento de 0x30 bytes (`(struct Item *)base + i`) vira o `mult rd,rs,rt` de 3 operandos do R5900, com a constante em registro (`addiu $v1,$zero,0x30`). O cc1 não decompõe em shifts. A multiplicação por 16 (potência de 2) vira `sll`.
- **Assembly:** `addiu $v1,$zero,0x30` (delay slot) / `sll $v0,$v0,4` / `mult $v1,$a1,$v1` / `addu`.
- **Prova:** `FUN_0017d7f0`.
- **Contraste:** escrever `(i << 5) + (i << 4)` gera `sll`/`addu`, 12 palavras em vez de 10.

### `ctor-returns-this` — construtor devolve `this`

- **Regra:** construtores no estilo g++ 2.95 devolvem `this`. Declare o retorno como ponteiro e termine com `return self;`. O registro salvo `$s0` usa `sq`/`lq` (128 bits); só `$ra` usa `sd`/`ld`.
- **Assembly:** `sq $s0,0x10($sp)` / `sd $ra,0x0($sp)` / `jal base_ctor` / `daddu $s0,$a0,$zero` ... `daddu $v0,$s0,$zero` ... `lq $s0` / `ld $ra`.
- **Prova:** `FUN_001328d8` (família twin-0024, 3 cópias, propagada).
- **Contraste:** a versão `void` perde o `daddu $v0,$s0,$zero` e o agendamento muda (15 palavras).

### `vtable-address` — vtables como `extern char D_x[]`

- **Regra:** a vtable entra como **endereço**. Declare `extern char D_x[];` e atribua `self->vt = D_x;`. Uma declaração `extern void *D_x;` faz o cc1 **carregar** o conteúdo (`lw`).
- **Assembly:** `lui $v0,%hi(D_003C7990)` / `addiu $v0,$v0,%lo(D_003C7990)`. O contraste tem `lw $v0,%lo(...)($v0)`.
- **Prova:** `FUN_00326e38`, o modelo de destrutor com `delete` da Fase 6, que inclui a ordem `vt = own; call(self); vt = base; if (flags & 1) delete(self);`.

### `const-in-register` — constante comparada e gravada

- **Regra (achada pelo permuter):** quando o jogo carrega a constante num registro (`addiu $v1,$zero,0xF`), compara registro com registro (`slt $v0,$v1,$v0`) e põe a store no delay slot de um `bnel`, a fonte passa a constante por uma variável `int`: `int max = 15; if (*p > max) *p = max;`. Com o literal direto, o cc1 gera `slti`/`bnez` e a store fora do delay slot.
- **Assembly:** `lh $v0,0($a0)` / `addiu $v1,$zero,0xF` / `slt $v0,$v1,$v0` / `bnel $v0,$zero,L` / `sh $v1,0($a0)` / `L: jr $ra` / `nop`.
- **Prova:** `FUN_0016b408`; histórico em `decomp/toolchain/permuter/FUN_0016b408/`.

### `goto-loop` — laço que o otimizador de laços não vê

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (laço com `for`) já casa `FUN_00100ef8`; não é preciso `goto`. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** em `FUN_00100ef8`, o jogo mantém dentro do laço `addiu $v1,$zero,0xB8` / `lui $v0,%hi(D_006C2D60)` / `mult $v1,$a1,$v1` / `addiu %lo` / `addiu $a1,$a1,1` / `slt` / `addu` / `bnez` com o `sw $zero,0x44($v0)` no delay slot. Não há redução de força nem código invariante movido para fora do laço.
- **Regra:** o `loop.c` do cc1 2.95 só otimiza laços marcados por `for`/`while`/`do` (notas `LOOP_BEG`/`LOOP_END`). Quando o corpo do laço do jogo recalcula o endereço a cada passada, escreva o laço com `goto`: `int n = D; int i = 0; if (n > 0) { again: a[i].f = 0; i++; if (i < n) goto again; }`.
- **Prova:** `FUN_00100ef8` (15 palavras).
- **Contraste:** o mesmo laço com `for` sai com contador decrescente, endereço somando `0xB8` a cada passada e `lui`/`%lo` fora do laço: 14 palavras.
- **Hipótese:** o fonte original pode ter sido uma macro ou laço escrito à mão com `goto`. Também pode ter sido compilado com o otimizador de laços desligado nessa unidade. Confiança baixa sobre a forma original; a regra só garante os bytes.

### `if-return-movn` — booleano por `if/return`

- **Regra:** `if (x) return 0; return 1;` (ou `int r = 1; if (x) r = 0; return r;` com `x` calculado depois da chamada) vira `addiu $a0,$zero,1` / `movn $a0,$zero,$v0` / `daddu $v0,$a0,$zero`. A expressão `return x == 0;` (ou `!x`) dá `sltu $v0,$v0,1`, duas palavras a menos.
- **Prova:** `FUN_00100520` (15 palavras).
- **Contraste:** `return (FUN_00188fc8(key) & o->f58) == 0;` dá 13 palavras.
- **Cuidado:** se `r = 1` for atribuído antes de uma chamada, o cc1 guarda `r` em `$s1` (salvo com `sq`/`lq`) e a função cresce para 17 palavras.

### `do-while-align` — cabeça de laço alinhada em 8 bytes

- **Fato observado:** o cc1 2.95.3-136 escreve `.p2align 3` antes do rótulo de todo laço que ele reconhece (`for`, `while`, `do`). Se a cabeça cai fora de um múltiplo de 8, o montador põe um `nop` antes dela. No asm do splat, 3.946 dos 4.222 desvios para trás saltam para um endereço alinhado em 8; em 1.886 deles a instrução anterior ao alvo é um `nop`.
- **Regra:** quando o laço do jogo tem esse `nop` antes da cabeça e o contador cresce, escreva `if (n > 0) do { i++; } while (i < n);`. Com `for`/`while`, o cc1 inverte o contador para decrescente. Com `goto` (regra `goto-loop`), o cc1 não vê laço e não alinha.
- **Assembly:** `blez $a0` / `daddu $v1,$zero,$zero` / `addiu $v1,$v1,1` / `nop` / cabeça: `slt` + 3 `nop` (regra `loop6`) / `bnez` / `addiu $v1,$v1,1` no delay slot.
- **Prova:** `func_00102B78` (família twin-0015, 3 cópias, propagada).
- **Contraste:** a mesma forma com `goto` dá 13 palavras, sem o `nop` de alinhamento. O jogo tem 14.
- **Cuidado (levantado com `-O2`; `goto-loop` está obsoleta com `-Os`):** `goto-loop` valia quando o corpo do laço tinha código invariante que o jogo **não** tira do laço. Se a cabeça do laço do `goto` cair alinhada por acaso, as duas formas podem casar (`func_00102D28`).

### `float-arg-order` — ordem das conversões de argumentos `float`

- **Regra:** no EABI do R5900, argumentos `float` vão para `$f12`, `$f13`... e argumentos inteiros para `$a0`, `$a1`..., cada grupo na sua ordem. Mudar a posição do `int` no protótipo não muda nenhum registro. Muda a ordem em que o cc1 calcula os argumentos, da direita para a esquerda. Quando o jogo converte primeiro o valor de `$f12`, os `float` vêm antes do `int` no protótipo.
- **Assembly:** `lwc1 $f12,4($a1)` / `cvt.s.w $f12,$f12` / `lwc1 $f13,8($a1)` / `cvt.s.w $f13,$f13` / `jal` / `lw $a0,0xC($a1)` no delay slot.
- **Prova:** `FUN_001034c0`.
- **Contraste:** `FUN_00196c40(int, float, float)` dá as mesmas 12 palavras, mas converte `$f13` antes de `$f12`: 4 palavras diferem.

### `vcall-dup-branch` — chamada virtual g++ com a alocação do jogo

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (a chamada direta, sem `if/else`) já casa `FUN_00139980`; não duplique os ramos. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** os *thunks* de chamada virtual do jogo (entrada de vtable de 8 bytes `{ short delta; short index; fn }`, chamada `fn((char *)o + delta, ...)`) copiam o objeto para `$v1` (`daddu $v1,$a1,$zero`) e usam `$v0` para a vtable e para `fn`. A chamada escrita de forma direta sai com as mesmas 12 instruções e o mesmo agendamento, mas com o objeto em `$a2` e a vtable em `$v1`.
- **Regra (achada pelo permuter, `FUN_00139980`, 12 s):** repita a mesma chamada nos dois ramos de um `if/else` sobre `o->vt`: `if (o->vt) return o->vt[k].fn((char *)o + o->vt[k].delta, arg); else return /* igual */;`. O cc1 funde os ramos idênticos (nenhum teste é emitido), mas a alocação de registros passa a ser a do jogo.
- **Assembly:** `addiu $sp,-0x10` / `daddu $v1,$a1,$zero` / `sd $ra` / `daddu $a1,$a0,$zero` / `lw $v0,8($v1)` / `lh $a0,8k($v0)` / `lw $v0,8k+4($v0)` / `jalr $v0` / `addu $a0,$v1,$a0` no delay slot.
- **Prova:** `FUN_00139980`. Com a mesma forma casaram `FUN_00139bd8`, `FUN_0013bc00`, `FUN_0013f770`, `FUN_0013faf0` e os 7 thunks pulados no lote `20261205-170009-001-fase8-001019f0` (`FUN_0011ba08`, `FUN_0011dcf8`, `FUN_0011e9a0`, `FUN_0011fe08`, `FUN_00120a40`, `FUN_00121dd0` e `FUN_001333c0`, este com o objeto vindo de `FUN_0025a298(this + 4)->x830`).
- **Contraste:** a chamada simples, sem `if/else`: 5 palavras diferem (`$a2`/`$v1` no lugar de `$v1`/`$v0`).
- **Fora das chamadas virtuais:** o permuter achou o mesmo truque em `FUN_00147e10` (leitura `volatile` de `D_004D5B78+8` que deixa o valor em `$v0`): `if (&D) D.c; else D.c;` põe endereço e valor em `$v0`; a leitura simples usa `$v1`. Com `-Os` (07/12) a leitura simples já casa.
- **Cuidado:** o mecanismo exato não está explicado (provavelmente a ordem dos pseudo-registros criados para os dois ramos). O truque **não** resolveu as diferenças `$v0`/`$v1` de `FUN_0014f820`, `FUN_0015e6d8` e `FUN_0015e718` (as variantes com ramos iguais pioram).

### `if-else-order` — ordem dos ramos de um `if/else`

- **Regra:** o cc1 põe o bloco `then` logo depois do desvio condicional e o `else` no alvo. A ordem dos ramos na fonte decide o sentido do desvio (`beqz` ou `bnez`) e qual store fica em cada delay slot. Quando o jogo cai primeiro no ramo de `x == 0`, escreva `if (!x) ... else ...`.
- **Assembly:** `bnez $a0,L` / `addiu $v0,$zero,0x80` (delay slot) / `jr $ra` / `sw $zero,%gp_rel(D_003F78C0)($gp)` / `L: jr $ra` / `sw $v0,%gp_rel(D_003F78C0)($gp)`.
- **Prova:** `FUN_00169c58`. A mesma ideia (retorno antecipado no ramo nulo: `if (p == 0) return 0;`) casou `FUN_001748d8`.
- **Contraste:** `if (on) D = 0x80; else D = 0;` dá `beqz` e as stores trocadas: 3 palavras diferem.

### `reuse-temp` — uma temporária reutilizada na cópia de palavras

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (`o->a = s->a; o->b = s->b;`) já casa `FUN_001a7560`. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** em `FUN_001a7560` o jogo copia duas palavras de `*s` para `*o` usando só `$v1` (`lw $v1,0($a1)` / `sw $v1,0($a0)` / `lw $v1,4($a1)` / `sw $v1,4($a0)`).
- **Regra (achada pelo permuter, 2 s):** escreva a cópia com uma única variável: `int t = s->a; o->a = t; t = s->b; o->b = t;`. Sem a variável, o cc1 usa `$a2` para a primeira palavra e `$v1` para a segunda.
- **Prova:** `FUN_001a7560` (6 palavras).
- **Contraste:** `o->a = s->a; o->b = s->b;` dá 2 palavras diferentes.
- **Cuidado:** a variante com duas variáveis (`int a = ..; int b = ..;`) também dá 2 palavras diferentes; precisa ser a mesma variável reatribuída. Isso reabre a nota abaixo sobre `FUN_00172018`/`FUN_001726d8` (não testado nelas).

### `guard-return-first` — guarda de faixa com retorno antecipado

- **Regra:** quando o jogo testa o intervalo com `sltiu` + `beqz` para um `return 0` no fim e calcula o resultado logo depois do desvio, escreva `if (i >= 4) return 0; return base + (i * K + C);`. A forma `if (i < 4) return ...; return 0;` põe o `return 0` primeiro e inverte o desvio. A soma `i * K + C` entre parênteses reproduz a ordem `mult` / `addiu` / `addu`.
- **Assembly:** `sltiu $v0,$a1,4` / `beqz $v0,L` / `addiu $v0,$zero,0x82` (delay) / `mult $v0,$a1,$v0` / `addiu $v0,$v0,0xF14` / `jr $ra` / `addu $v0,$a0,$v0` / `L: jr $ra` / `daddu $v0,$zero,$zero`.
- **Prova:** `func_001A84C0` (9 palavras).
- **Contraste:** `if (i < 4) return ...; return 0;` dá 6 palavras diferentes.

### `ptr-arith-index` — índice de tabela como aritmética de ponteiro

- **Fato observado:** em `FUN_001c02a8` o jogo carrega `addiu $v1,$zero,0x78` e o `lui`/`addiu` da tabela em `$v0`, multiplica em `$a0` e grava `sb $a1,2($a0)`. Com `D[i].b2 = v` o cc1 gera as mesmas instruções com os registros trocados.
- **Regra (achada pelo permuter, 6 s):** escreva `(D + i)->campo`. A árvore de expressão passa a somar o endereço da tabela depois do `mult`, e a alocação de registros é a do jogo. Também casou `FUN_001c0210` (`(D + i)->b1 & 0xF`).
- **Prova:** `FUN_001c02a8` (7 palavras).
- **Contraste:** `D[i].b2 = v;` dá 2 palavras diferentes.
- **Cuidado:** não resolve os *getters* da mesma tabela (`FUN_001cd490`, `FUN_001ccca8`, `FUN_001aa800`, `FUN_001cd120`): ali o jogo soma o endereço da tabela em `$v0` e lê com `lw $v0,off($v0)`, e o cc1 soma em `$a0`. Ficaram a 2 palavras e foram pulados.

### `or-of-flags` — OU de dois bytes de flag

- **Regra:** `return A || B;` com `A` e `B` bytes em `$gp` dá `lb`/`bnez` (com `daddu $v1,$zero,$zero` no delay slot), `lb`/`beqz` com `nop` e `daddu $v0,$v1,$zero` no fim. É preciso o `.extern` antecipado (regra `gp-extern-first`), porque nenhum `lb` cai em delay slot.
- **Prova:** `FUN_001b3538` (9 palavras). Lido de trás para a frente, o jogo parece `A == 0 && B != 0`, mas essa forma não casa (ver contraste).
- **Contraste:** `if (!A) { if (B) r = 1; } return r;` vira `sltu` e dá 7 palavras.

### `temp-per-store` — temporário em alguns dos stores recarregados

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (os cinco stores diretos) já casa `FUN_001df700`. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** `o->q->a = 0; ... o->q->e = 0;` recarrega `o->q` a cada store (os stores podem sobrescrever `o->q`). O jogo usa só `$v0` nas cinco recargas; o cc1 alterna `$v0`/`$v1`.
- **Regra (achada pelo permuter, que chegou à pontuação 10 com temporários em `b` e `e`; completada à mão):** `t = o->q; t->b = 0;` e `t = o->q; t->d = 0;` nos stores 2 e 4. Dos 32 subconjuntos de stores com temporário, 13 casam, entre eles `{b, d}` e `{b, d, e}`.
- **Prova:** `FUN_001df700` (11 palavras).
- **Contraste:** os cinco stores diretos dão 2 palavras diferentes (`$v1` na 2ª e na 4ª recarga).

### `ne-and-return` — retorno 0/1 para dois valores

- **Regra:** `if (b != 2 && b != 0x12) return 1; return 0;` põe o `addiu $v0,$zero,1` no delay slot do segundo `bne` e o `daddu $v0,$zero,$zero` do retorno 0 logo depois. `return (b == 2 || b == 0x12) ? 0 : 1;` e `if (b == 2 || ...) return 0; return 1;` dão `nop` extra e outro layout (9 palavras contra 8).
- **Prova:** `func_001DDB80` (8 palavras).
- **Contraste:** `if (b == 2 || b == 0x12) return 0; return 1;`.

### `small-array-address` — getter de endereço com tamanho conhecido

- **Regra:** `extern char D_x[8];` (tamanho ≤ 8, small-data) faz o cc1 usar a macro `la`, que expande em duas palavras e deixa o delay slot do `jr` em `nop`: `lui $v0,%hi` / `addiu $v0,$v0,%lo` / `jr $ra` / `nop` (16 bytes). Com `extern char D_x[];` (tamanho desconhecido) o cc1 escreve `lui`/`%lo` explícitos e põe o `addiu` no delay slot (12 bytes).
- **Prova:** `func_00278528` (família twin-0113: 21 cópias casadas à mão na faixa e 52 propagadas).
- **Contraste:** `D_x[]` dá 3 palavras em vez de 4.

### `negative-slti` — teste de sinal

- **Regra:** `return o->s312 < 0;` vira `srl $v0,$v0,31`. O jogo tem `slti $v0,$v0,0`, que sai de `if (o->s312 < 0) return 1; return 0;`.
- **Prova:** `FUN_00296c18` (3 palavras).
- **Contraste:** `return x < 0;` difere na terceira palavra.

### `ptr-minmax-clamp` — clamp com `movz` entre endereços na pilha

- **Fato observado:** `FUN_001111e0` grava `v`, `0` e `5` na pilha, escolhe um **endereço** com `movz` duas vezes e relê o valor.
- **Regra:** escreva o clamp com `min`/`max` inline que devolvem ponteiro: `v = *pmin(pmax(&v, &lo), &hi);`. É a forma que `std::min`/`std::max` por referência geram.
- **Prova:** `FUN_001111e0` (32 palavras).
- **Contraste:** `if (v < 0) v = 0; if (v > 5) v = 5;` mantém o valor em registrador e não usa a pilha.

### `goto-loop-align` — laço não otimizado, mas alinhado

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (o mesmo corpo com `do/while`) já casa `FUN_00166640`; não é preciso `goto` nem o laço vazio. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** em `FUN_00166640` o jogo recalcula `addiu %lo` dentro do laço (nada vai para registrador salvo), e a cabeça do laço está alinhada em 8 com um `nop` antes dela.
- **Regra:** escreva o laço com `goto` (regra `goto-loop`) e ponha `do { } while (0);` logo depois do rótulo. O laço vazio deixa o `.p2align 3` na cabeça sem fazer o `loop.c` ver o laço inteiro.
- **Prova:** `FUN_00166640` (26 palavras). A mesma forma casou `FUN_00148358`. `FUN_001484b0` e `FUN_00166820` (esta com o no-op `i++; i--;` antes da chamada) casam no `diff_function.py`, mas ficaram puladas: com tamanho `0x7c`, o `.p2align 3` arredonda a seção do objeto C para `0x80` e o SHA do build falha.
- **Contraste:** o mesmo corpo com `do/while` move o endereço da tabela para `$s1` e muda o quadro de pilha (22 palavras diferem).

### `empty-do-barrier` — `do { } while (0);` como barreira de agendamento

- **Regra:** quando o jogo faz cópias campo → global estritamente na ordem, use uma temporária por tipo (regra `reuse-temp`) e um `do { } while (0);` onde o agendador ainda adiantaria a carga seguinte.
- **Prova:** `FUN_00166428` (21 palavras).
- **Contraste:** sem o laço vazio, a carga de `$f0` seguinte sobe para antes do store anterior (6 palavras diferem).
### `ctor-base-args` — argumentos repassados ao construtor base

- **Fato observado:** em `FUN_0013a220` o prólogo é `sq $s0` / `sq $s1` / `daddu $s0,$a0,$zero` / `sd $ra` / `jal FUN_0011b358` com `daddu $s1,$a1,$zero` no delay slot.
- **Regra:** declare o construtor base com o segundo parâmetro e chame `FUN_0011b358(self, a1);`. O argumento já está em `$a1`, então nenhuma instrução é acrescentada; muda só a ordem do prólogo.
- **Prova:** `FUN_0013a220` (23 palavras).
- **Contraste:** `FUN_0011b358(self);` difere em 2 palavras (`daddu $s0` antes de `sq $s1`).
- **Hipótese:** o construtor base original recebe esse argumento (confiança média; confirmar na própria `FUN_0011b358`).

### `result-if-else` — resultado em variável nos dois ramos

- **Regra:** quando o jogo faz `beqz` para o bloco que zera `$v0`, com a segunda chamada logo depois do desvio, escreva `int r; if (f()) r = g(); else r = 0; return r;`.
- **Prova:** `FUN_00186448` (28 palavras); a mesma forma casou `FUN_001864b8`, `FUN_001865c8`, `FUN_00186638`, `FUN_001866a8` e `FUN_001867b8` (lote `20261207-052637-002-fase8-00179788`).
- **Contraste:** `if (f()) return g(); return 0;` dá `bne` e põe o zero primeiro (27 palavras).

### `scalar-alias-reload` — recarga depois de store em global

- **Fato observado:** em `FUN_00182690` o jogo relê o primeiro campo do nó (`lw $v0,0($a0)`) depois de gravar o global `D_003FAF60`.
- **Regra:** acesse esse campo como escalar, `*(struct N **)n`. O cc1 2.95 supõe que um global escalar em endereço fixo não se sobrepõe a um membro de struct em endereço variável.
- **Prova:** `FUN_00182690` (25 palavras).
- **Contraste:** com `n->next` o valor é reaproveitado do registrador e a função fica menor.

## Observações que ainda não viraram entrada

- **Duas formas de achados do permuter sem entrada (lote `20261206-015208-002-fase8-0018df00`):** `FUN_0019e4a0` só casou com uma temporária `int new_var = o->w304; e->c48 = new_var;` (sem ela o cc1 estreita o `lw` de 32 bits para `lbu` porque só o byte baixo é gravado); `FUN_001929a8` só casou com `do { new_var = -1; o->x10 = new_var; } while (0);` para o segundo `-1`. Sem contraste isolado ainda, por isso não viraram entradas.
- **Chamadas virtuais com objeto vindo de uma chamada ou com muitos argumentos:** `FUN_0019d108`, `FUN_0019d150` e `FUN_001a9f50` (objeto devolvido em `$v0`) ficam a 2 palavras (`fn` em `$a2` contra `$v1`); `FUN_001a9280` a 4. `vcall-dup-branch` piora todas (testar `o->vt` ou `o` duplica o código); permuter 4 min sem melhora.

- **Array de tamanho conhecido vira small-data (lote `20261205-170009-003-fase8-00164e08`):** com `extern unsigned char D_x[];` (tamanho desconhecido) o cc1 escreve `lui`/`%lo` explícitos; com `D_x[2]` (≤ 8 bytes) ele usa a macro `la` e, com `.extern`, o ps2eeas gera `addiu $v0,$gp,%gp_rel(D_x)`. O inverso também vale: declarar `extern int D_x[];` e ler `D_x[0]` força `lui`/`lw` mesmo em `.sdata` (usado em `FUN_0016d0b8`, que ficou a 2 palavras). Ainda sem função casada que prove o ponto, por isso não virou entrada.
- **Registro único `$v0` em cópias sequenciais:** `FUN_00172018` e `FUN_001726d8` copiam 4 valores usando só `$v0`, sem intercalar; o cc1 alterna `$v0`/`$v1`. `volatile` reproduz a ordem, mas não a alocação; um temporário único é desfeito pela propagação de cópias. Causa em aberto.

- **`cvt.w.s` aparece como `.word` no splat:** o spimdisasm não decodifica `cvt.w.s` do R5900 e emite `.word 0x46000064  # cvt.w.s $f1, $f0`. Leia o comentário da linha. `(int)` de um `float` sai como `cvt.w.s` + `mfc1 $v0`. Casados assim no lote `20261205-170009-001-fase8-001019f0`: `FUN_001085f8` e `func_001022A8`.
- **Ordem das stores no fim de um bloco:** em `FUN_0010a600`, `o->x80 = 0; o->x90 = 0;` sai na ordem inversa. A fonte que casa escreve `x90` primeiro. É o mesmo efeito de `FUN_0017ea30`, mas `FUN_001328d8` mostra que nem sempre a ordem importa.
- **`$v0` em vez de `$v1` para um campo lido depois de uma store (achado do permuter):** em `FUN_00109e68`, `o->fa0[i] = v; if (i == o->cur) ...` lê `o->cur` em `$v1`; o jogo usa `$v0`. O no-op `o++; o--;` entre a store e a leitura dá os bytes do jogo. O mesmo truque casou a função irmã `FUN_00109e30` sem rodar o permuter. Não serviu para as chamadas virtuais abaixo nem para `func_0011BA38`. Ainda não há contraste que explique o mecanismo, então não virou entrada. Com `-Os` (07/12) a forma simples já casa `FUN_00109e68`: o no-op era efeito do `-O2`.
- **Chamada virtual no estilo g++ 2.95:** a entrada da vtable tem 8 bytes, `{ short delta; short index; fn }`. A chamada é `fn((char *)o + delta, ...)`. Os 6 *thunks* `FUN_0011ba08`, `FUN_0011dcf8`, `FUN_0011e9a0`, `FUN_0011fe08`, `FUN_00120a40` e `FUN_00121dd0` têm a forma certa, mas a alocação de registros do cc1 é outra: `$a2`/`$v1` em vez de `$v1`/`$v0`. Ficaram pulados no lote 2, com o melhor resultado do permuter em 2 palavras. **Resolvido** no lote `20261205-170009-002-fase8-00139980` pela entrada `vcall-dup-branch`: todos casam com o `cc1` em C. A entrada ficou obsoleta com `-Os` (07/12): a chamada direta já casa `FUN_00139980`; os outros thunks não foram retestados na forma direta.

- **Ordem de stores para globais diferentes:** em `FUN_0017ea30`, `D_003F7D38 = x; D_003F7D34 = x;` sai na ordem inversa, e a fonte que casa escreve `D_003F7D34` primeiro. As comparações que mascaram campos de relocação (`probe_compile.py`, `check_codegen.py`) **não veem** troca de símbolos `%gp_rel`. Na primeira tentativa desta fase, o build completo falhou no SHA por isso, em 2 palavras. Desde esta fase, `decomp/tools/diff_function.py` confere os símbolos de `%hi`/`%lo`/`%gp_rel`/`jal` no deslocamento certo dentro da função; antes, o índice usava o offset de arquivo e a conferência nunca acontecia. Use sempre o `diff_function.py` antes de listar uma função.
- O agendador do cc1 reordena stores independentes: em `FUN_001328d8`, `flags |= 1; vt = ...` e a ordem inversa geram os mesmos bytes. Não use a ordem das stores como evidência da ordem no fonte.
- Com uma variável de resultado e `if/else` (`r = cond ? p : q`), o cc1 2.95.3-136 usa `movz`/`movn` do R5900, não desvios. `FUN_002bcdc0` mostra que o jogo às vezes tem desvio nessa forma; a causa ainda está em aberto (ver `docs/PERMUTER.md`).
- **`diff_function.py` não vê o preenchimento da seção (lote `20261207-031139-001-fase8-00100000`):** um laço `for`/`while` emite `.p2align 3`, e a seção da função passa a ter tamanho múltiplo de 8. Se o tamanho original não for múltiplo de 8 (`FUN_001034f0`, 0x74), o `diff_function.py` aprova, mas o build ganha bytes e o SHA falha. Quando a cabeça do laço já cai alinhada sem `nop`, escreva o laço com `goto`. **Tratado na ferramenta (07/12):** o `relocatable_c.py` mantém o `.p2align` (o `nop` interno), apara o preenchimento do fim da seção e recusa seção com tamanho diferente de `fim - início`; o contorno com `goto` deixa de ser necessário.

### `inline-ctor-this` — struct local inicializada por um "construtor" inline

- **Fato observado:** em `FUN_00173028` o jogo grava o primeiro `float` com `swc1 $f0,0x10($sp)`, põe `addiu $v0,$sp,0x10` e grava os outros dois por `$v0`; o mesmo registro vai para `$a0`.
- **Regra:** inicialize a struct por uma função `static inline` que recebe o ponteiro (`set(&v, x, y, z)`), como um construtor C++ inline.
- **Prova:** `FUN_00173028` (32 palavras).
- **Contraste:** `v.x = ...; v.y = ...; v.z = ...;` direto não casa (31 palavras, stores por `$sp`).

### `varargs-next-arg` — ponteiro de argumentos variáveis

- **Fato observado:** `FUN_00196698` salva `$a2`..`$t3` em `0x60($sp)`..`0x88($sp)` e passa `addiu $a3,$sp,0x60` adiante.
- **Regra:** declare a função com `...` e calcule `(char *)__builtin_next_arg(fmt) - 0x30`, em que `0x30` é 8 bytes por registrador inteiro não nomeado (8 menos os 2 nomeados). Não precisa de `#include`.
- **Prova:** `FUN_00196698` (29 palavras).
- **Contraste:** `__builtin_next_arg(fmt)` puro passa `$sp+0x90`: 1 palavra difere.

### `do-while-call-args` — ordem dos argumentos depois de stores pelo mesmo registrador

- **Fato observado:** em `FUN_001ca648` o jogo faz `sw $v0,0x110($a0)`, `addiu $a0,$a0,0xA8`, `jal FUN_00108588` e deixa `addiu $a1,$zero,0x4` no delay slot.
- **Regra:** envolva a chamada em `do { FUN_00108588(o->sub, 4); } while (0);`.
- **Prova:** `FUN_001ca648` (27 palavras); a mesma forma casa `FUN_001ca520` e `FUN_001ca6b8`.
- **Contraste:** a chamada direta põe o `li $a1` antes do `jal` e o `addiu $a0` no delay slot: 2 palavras diferem.
### `volatile-store-order` — store que não pode ser adiada

- **Fato observado:** em `FUN_001f32a0` o jogo grava a vtable (`sw $v0,0x8($s0)`) antes de `mul.s` e da carga de `D_003F736C`; a store comum é empurrada para depois pelo agendador.
- **Regra:** escreva só essa store como `volatile`: `*(char * volatile *)&o->vt = D_x;`. Em `FUN_001e6860` foi preciso marcar também o global lido em seguida como `volatile`. O `do { } while (0);` (regra `empty-do-barrier`) não serviu em `FUN_001e6860`: gerou uma palavra a mais.
- **Prova:** `FUN_001f32a0` (32 palavras).
- **Contraste:** a store sem `volatile` difere em várias palavras.
- **Hipótese:** o fonte original provavelmente não usava `volatile`; a regra só garante os bytes. Confiança baixa sobre a forma original.

### `inline-address-arg` — endereço de local inicializado por "construtor" inline

- **Fato observado:** em `FUN_001caf90` o jogo calcula `addiu $a0,$sp,0x10` direto para o `memset` da matriz e só depois da chamada seguinte guarda o endereço em `$s2`.
- **Regra:** faça a primeira chamada por uma função `static inline` que recebe o ponteiro (`clear_mtx(&mtx)`).
- **Prova:** `FUN_001caf90` (252 palavras).
- **Contraste:** `FUN_00374bec(&mtx, 0, sizeof(mtx));` direto guarda o endereço em `$s1` antes do `memset`: 11 palavras diferem.

## Observações do lote `20261208-123610-001-fase8-valor` (sem entrada)

- **Temporários de chave em níveis de pilha (`FUN_001ac028`):** a busca escrita como macro (arrays no bloco) e a leitura como função `static inline` com o próprio array dão o layout de 12 chaves do jogo e o cache dos endereços só na busca; as chaves em `{ }` em volta da chamada inline mudam o layout.
- **Bits de `float` por duas uniões em função inline (`FUN_0027c0a8`):** uma união só, no chamador, deixa um `daddu` a mais depois da conversão.
- **`sqrtf` (`FUN_00109f40`):** o callee precisar se chamar `sqrtf` e os `nop`s antes do `div.s` viraram regras do build (abaixo).

## Regras do build para raiz e divisão (`probe_compile.py`)

As duas são aplicadas no assembly do cc1 junto com a `loop6`, antes do ps2eeas, no build, no `diff_function.py`, no permuter e no `match_newlib.py`.

- **`sqrtf-name`:** o cc1 só embute `sqrt.s` (com a chamada de reserva para número negativo) quando a função se chama `sqrtf`; no jogo ela é a `FUN_0036e610`. Em `jal`/`j`, o nome exato `sqrtf` vira `FUN_0036e610`. Assembly que define a própria `sqrtf` não é tocado.
- **`fdiv-block-start`:** no executável original nenhum `div.s`/`sqrt.s`/`rsqrt.s` está nas duas primeiras instruções de um bloco (depois de um rótulo ou do delay slot de um desvio); `tests/test_fdiv_block_start.py` confere isso no asm inteiro. O build completa com `nop`s até 2 instruções. Chamada (`jal`) e entrada de função não abrem bloco. Os casos com "3 `nop`s" são o delay slot de um `jal` mais os 2 da regra. Provas: `FUN_00109f40` (depois de rótulo) e o build inteiro com o mesmo SHA-256. Hipótese ainda sem prova em C: o caso logo depois de um desvio sem rótulo. Se uma macro de duas palavras puder estar no começo do bloco, o build não completa (erra para o lado de não casar).
