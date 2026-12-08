# docs/matching

`decomp/include/known_functions.h` (assinaturas das funções já casadas) se regenera com `python decomp/tools/known_prototypes.py` (`--check` confere se está em dia) e o kit dos candidatos o passa ao m2c via `--context`; o cabeçalho não entra no build.

Tabelas de saltos (`jtbl_`) são suportadas no build relocável e no `diff_function.py`: o C usa a tabela do jogo, que fica no mesmo endereço e passa a apontar para dentro do código C (`decomp/tools/jump_tables.py`; o asm versionado não muda). Limites, todos recusados com erro: tabela com entradas (valores ou quantidade) diferentes das do jogo, tabela usada por mais de uma função, destino fora da função, `jtbl_` fora de `%hi`/`%lo`, e fonte de terceiros; várias tabelas na mesma função são aceitas. O `propagate.py` e o permuter continuam sem aceitar `jtbl_`.
