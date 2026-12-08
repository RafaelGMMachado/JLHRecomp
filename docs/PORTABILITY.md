# Portabilidade do `decomp/src`

O port nativo (`port/`) vai compilar `decomp/src` sem alterações. Estas regras valem para o **C novo**; o que já existe está registrado numa base que só pode diminuir.

## Regras para o C novo

1. Inclua os tipos compartilhados pelo caminho relativo: `#include "../include/common.h"` (`s8`…`u64`, `f32`, `f64`). O caminho relativo funciona no build, no `probe_compile.py` e na chave do cache de objetos, sem `-I`. Não repita os typedefs no `.c`.
2. Nunca escreva `long`: tem 64 bits no EE e 32 no Windows. Use `s64`/`u64` (no EE continuam sendo `long`, o código gerado é o mesmo). Para sufixo de constante grande, converta: `(u64)0xE009 << 20`.
3. Não guarde ponteiro em `int`: declare o campo ou parâmetro como ponteiro. Não converta literal em ponteiro (`*(s32 *)0x3F0000`); declare o símbolo (`extern s32 D_003F0000;`).
4. Struct de nome real conhecido (ou usada por mais de uma função) vai para um header em `decomp/include/structs/`, como `typedef struct Nome { ... } Nome;`, incluído por `#include "../include/structs/nome.h"`. Dentro do header: `#include "../common.h"`. Nome e campos não confirmados continuam sendo hipóteses.
5. Trave o layout: `JLH_ASSERT_OFFSET(Nome, campo, 0x58);` e, se o tamanho for conhecido, `JLH_ASSERT_SIZE(Nome, 0x60);`.
6. Declare toda função chamada.

Mudar um `.c` casado continua exigindo a prova byte a byte (build e SHA-256).

O `permute.py` pré-processa o `base.c` quando a fonte tem `#include`. Por isso o `found.c` vem com os headers expandidos: leve só a mudança do corpo para o `.c` original.

## Portão

```
python decomp/tools/check_portability.py
```

Leva alguns segundos e precisa do `zig` no PATH. Ele checa cada `.c` com o front end do clang do zig (`zig clang -cc1 -fsyntax-only`; o `zig cc -fsyntax-only` falha porque espera um `.obj`) para `x86_64` e `i386` Windows. São erros: `int-to-pointer-cast`, `pointer-to-int-cast`, `int-conversion`, `implicit-function-declaration`, `implicit-int`, `incompatible-pointer-types`, `incompatible-function-pointer-types`, além de qualquer erro de compilação (`static-assert` para as checagens de layout). O assembly do EE (`asm(...)`, `INCLUDE_ASM`) é neutralizado por `decomp/include/host_check.h`. O lint textual conta `long` (`lint:long`) e literal diferente de zero convertido em ponteiro (`lint:literal-pointer`), também nos headers de `structs/`.

A base é [`decomp/config/portability_baseline.tsv`](../decomp/config/portability_baseline.tsv) (arquivo, regra, contagem). O portão falha (código 1) se uma contagem passar da base; arquivo novo tem base zero. Código 2 é falha da ferramenta. Quando um arquivo melhora, o portão avisa: apague a linha ou regenere com

```
python decomp/tools/check_portability.py --update-baseline
```

Não regenere a base para silenciar uma violação nova.

O portão não prova que o código roda no host: `-fsyntax-only` não vê dependência de layout sem `JLH_ASSERT_*`, aritmética de ponteiro com offsets fixos (`p + 0x3A0`), endereços em dados nem diferenças de ponto flutuante.

## Decisão em aberto: port de 32 ou 64 bits

Contagens de 2026-12-07 (4239 arquivos):

| alvo | violações de compilação | arquivos |
|---|---|---|
| x86-64 | 115 (90 `int-to-pointer-cast`, 17 `pointer-to-int-cast`, 8 outras) | 43 |
| i386 | 8 | 7 |

Lint (vale para os dois): 82 violações em 54 arquivos (79 `long`, 3 literais convertidos em ponteiro).

**32 bits (i386).** A favor: ponteiro de 4 bytes como no EE, então os offsets das structs e o código que lê campos por offset continuam válidos, e há pouco a corrigir. Contra: alvo legado, limite de 4 GB, nem toda biblioteca e plataforma oferece 32 bits.

**64 bits (x86-64).** A favor: alvo atual e disponível em todas as plataformas. Contra: ponteiro dentro de struct passa a ter 8 bytes e muda os offsets seguintes; todo acesso por offset fixo (`*(s32 *)(self + 0x3A0)`, `char pad[N]` antes de campo) a uma struct com ponteiros passa a apontar para o lugar errado, e dados do jogo carregados em memória têm ponteiros de 4 bytes. Os números acima **subestimam** esse custo, porque o compilador só vê os casts, não os offsets.

Até a decisão, escreva o C novo limpo nos dois. Uma `JLH_ASSERT_OFFSET` depois de um campo ponteiro falha em x86-64 (`static-assert`) e o portão a reprova num arquivo novo: nesse caso a struct depende da decisão; registre isso ao adicionar a linha na base.
