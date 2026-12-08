# Mapa das flags

Gerado por `python decomp/tools/flag_survey.py`; não editar à mão. Cada função em C de `decomp/src/functions.tsv` é compilada com `-Os -G8` e com `-O2 -G8` e comparada com o ELF de referência (campos com relocação comparam só o opcode). Lista completa em [`flag_survey.tsv`](flag_survey.tsv).

## Totais

| Classe | Funções |
|---|---:|
| `ambas` | 4167 |
| `so_Os` | 0 |
| `so_O2` | 4 |
| `nenhuma` | 0 |
| total | 4171 |

## Faixas candidatas a arquivo `-O2 -G8`

Trechos contíguos, em ordem de endereço, só com `so_O2`/`ambas` e ao menos uma `so_O2`. `asm` conta funções em asm (censo) dentro do trecho; `asm entre fronteiras`, entre as duas `so_Os` vizinhas. Faixa é hipótese: a flag das funções em asm não foi medida.

**Sem fronteiras:** nenhuma função em C é `so_Os`, então o trecho abaixo cobre tudo o que foi medido e não delimita nenhum arquivo. O mapa não sustenta exceção por faixa.

| Primeira | Última | Funções em C | `so_O2` | asm | `so_Os` antes | `so_Os` depois | asm entre fronteiras |
|---|---|---:|---:|---:|---|---|---:|
| `func_00100518` (0x00100518) | `FUN_0039fe68` (0x0039fe68) | 4171 | 4 | 5846 | — | — | 5853 |

## Funções `so_O2`

- `FUN_001abf10` (0x001abf10)
- `FUN_001b33e8` (0x001b33e8)
- `FUN_001b3410` (0x001b3410)
- `func_001B6B90` (0x001b6b90)

Entre a primeira e a última (0x001abf10–0x001b6be0): 37 funções em C (33 `ambas`, 0 `so_Os`, 4 `so_O2`) e 65 funções em asm.
