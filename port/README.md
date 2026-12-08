# port/

Port nativo para PC, construído sobre o código de `decomp/src` (usado sem alterações) mais camadas de
plataforma. Nada daqui entra no build do decomp: o `decomp/` continua dando o SHA-256 da referência.

| Pasta | Conteúdo previsto |
|---|---|
| `game/` | cola entre o código decompilado e o port (ponto de entrada, laço principal, substituições de funções do SDK) |
| `platform/` | janela, tempo, threads, memória (o equivalente ao kernel/SDK do PS2) |
| `graphics/` | camada GS/GIF/VIF/VU1 ou renderizador novo (o jogo envia pacotes GIF e microcódigo VU1) |
| `audio/` | SPU2/IOP ou substituição do middleware de áudio (Seidel) e do Bink |
| `input/` | controles (pad do PS2 -> teclado/controle do PC) |
| `filesystem/` | leitura dos arquivos do jogo extraídos da ISO do próprio usuário (CDVD -> sistema de arquivos) |

O port anda em paralelo ao decomp. O que não depende do código do jogo em C começa já: a camada
gráfica (`graphics/`, ver [`GRAPHICS_RESEARCH.md`](../docs/port/GRAPHICS_RESEARCH.md)), testada com dumps
do GS e com o PS2Recomp (GPL-3.0) como referência de comportamento, sem copiar código dele. O código do
jogo em si (`game/`) só é portado por subsistema fechado.

A ordem do port por subsistema segue o [`CLOSURE.md`](../docs/progress/CLOSURE.md) (`decomp/tools/closure.py`).
