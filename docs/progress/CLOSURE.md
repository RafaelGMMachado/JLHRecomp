# Fechamento por subsistema

Gerado por `python decomp/tools/closure.py`; não edite à mão. Raízes em [`roots.tsv`](roots.tsv).
Um subsistema pode começar a ser portado quando a árvore de chamadas dele chegar a 100% em C.

## Definições

- **Alcançáveis**: funções a partir das raízes por arestas diretas (`jal`/`j` para início de função) e indiretas (endereço de função tomado no código, ou ponteiro de função em dados referidos pela função, seguindo ponteiros entre blocos de dados). Tabelas de salto (`jtbl_`) são internas.
- **Só indiretas**: não alcançadas só com arestas diretas. As indiretas são uma aproximação por excesso (a tabela inteira conta, mesmo que só uma entrada seja usada). `jalr` com ponteiro que não aparece como símbolo no código nem nos dados (montado em execução) não gera aresta.
- **Substituídas**: origem cxx_runtime, libc, middleware, sdk; o port troca por outra coisa. Ficam fora dos totais e a busca não desce nelas. Origem `unknown` conta como código a decompilar.
- **Bytes desbloqueados**: bytes em asm da subárvore exclusiva da função (árvore de dominadores): ela mesma mais o que só se alcança passando por ela. Converter a função não converte essa subárvore; o número mede quanto do fechamento depende dela. Em `blockers.tsv` vale o maior valor entre as raízes.
- Percentuais arredondados para baixo.

## Resumo

| Raiz | Funções | Bytes | % C (funções) | % C (bytes) | Diretas (% C bytes) | Só indiretas (funções / bytes) | Substituídas (funções / bytes) |
|---|---:|---:|---:|---:|---:|---:|---:|
| entrada | 6318 | 1801552 | 42.9 | 5.3 | 1280 (6.0) | 5038 / 1439388 | 178 / 46996 |
| frontend | 2825 | 765684 | 41.8 | 6.2 | 713 (6.3) | 2112 / 589216 | 128 / 39416 |
| carga_de_fase | 3636 | 1017576 | 42.4 | 6.1 | 1028 (6.6) | 2608 / 748328 | 127 / 34868 |
| personagem | 3419 | 947472 | 42.7 | 6.1 | 427 (8.8) | 2992 / 857912 | 119 / 33912 |
| camera | 442 | 97920 | 45.2 | 9.7 | 134 (6.7) | 308 / 61220 | 43 / 10836 |
| render | 2869 | 805484 | 41.4 | 6.0 | 357 (8.0) | 2512 / 728016 | 118 / 33764 |
| audio | 2810 | 764012 | 41.6 | 6.2 | 323 (7.1) | 2487 / 691300 | 122 / 34656 |
| save | 2792 | 755848 | 41.8 | 6.2 | 658 (6.4) | 2134 / 592744 | 117 / 33512 |

## entrada

- `FUN_00117e68`: Inicialização principal, chamada pelo ponto de entrada. Evidência: _start (sdk, 0x0031BFB8) chama FUN_00117e68; referencia "preMainLoop %dk %dk" e "f:/jla/src/game/core.cpp"
- `FUN_001171a8`: Laço principal do jogo (hipótese). Evidência: chamado só por FUN_00117e68; referencia "preLevelStart", "to level %s", "gameMiscSync" e "flashPlayerRun"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00117e68` | 1064 | 653324 |
| `FUN_0031e888` | 9232 | 613032 |
| `FUN_002c9a10` | 1084 | 310500 |
| `FUN_001c0d30` | 3984 | 136296 |
| `FUN_001171a8` | 3224 | 122992 |
| `FUN_002947c8` | 1792 | 107988 |
| `FUN_002cc930` | 1124 | 43868 |
| `FUN_00334b58` | 1216 | 41240 |
| `FUN_002cd0b8` | 2020 | 38228 |
| `FUN_002df468` | 432 | 36844 |
| `FUN_0032eee0` | 584 | 36680 |
| `FUN_002eab80` | 2096 | 36668 |
| `FUN_00147768` | 1292 | 35876 |
| `FUN_0032ead8` | 792 | 35772 |
| `FUN_0032e748` | 872 | 34496 |
| `FUN_002d99c8` | 324 | 32880 |
| `FUN_002eb4c8` | 956 | 32656 |
| `FUN_003341f0` | 124 | 31292 |
| `FUN_00335578` | 508 | 31168 |
| `FUN_002f6900` | 392 | 29016 |

## frontend

- `FUN_0032f908`: Preparação do frontend e dos menus SWF (hipótese). Evidência: referencia "frontend.swb", "char_sel.swb", "pause.swb" e "Before Front End"; chamado por FUN_001752c0
- `FUN_0032fcb8`: Carga das telas de frontend, seleção de personagem e créditos (hipótese; origem unknown). Evidência: referencia "frontend.lmp", "frontend.swb", "char_sel.swb", "credits.lmp"
- `FUN_0014fa38`: Estado de abertura do frontend (hipótese). Evidência: referencia "frontbik.lmp"; chama FUN_0032fcb8; sem chamador por jal
- `FUN_00335578`: Despacho de comandos das telas de menu (hipótese). Evidência: chama FUN_00335898 (strings "GAME_DATA", "numPlayers") e FUN_00338800 (strings "APPLY_OPTIONS", "BUY_ITEM", "CHAR_VIEW")

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00335578` | 508 | 516632 |
| `FUN_00337a30` | 972 | 440244 |
| `FUN_001cccc8` | 140 | 438980 |
| `FUN_001e3708` | 136 | 438840 |
| `FUN_001df088` | 464 | 438600 |
| `FUN_001e4468` | 328 | 179092 |
| `FUN_001ce5a0` | 10556 | 178764 |
| `FUN_0027c0a8` | 980 | 149776 |
| `FUN_002947c8` | 1792 | 125220 |
| `FUN_00163408` | 6052 | 66044 |
| `FUN_00165dd8` | 236 | 57220 |
| `FUN_00279340` | 716 | 56984 |
| `FUN_00258288` | 116 | 46336 |
| `FUN_002561a0` | 848 | 40052 |
| `FUN_0019d9b0` | 432 | 39204 |
| `FUN_0032eee0` | 584 | 36680 |
| `FUN_0032ead8` | 792 | 35772 |
| `FUN_0032e748` | 872 | 34496 |
| `FUN_0029e5e0` | 460 | 26384 |
| `FUN_0010f230` | 1832 | 24252 |

## carga_de_fase

- `FUN_001154c0`: Início de um novo mundo, chamado pelo laço principal. Evidência: referencia ";Core start new world"; chama FUN_00160d58 e FUN_001c0d30
- `FUN_00160d58`: Carga dos dados da fase. Evidência: referencia "Load World %s", "Level loaded %s" e "f:/jla/src/game/game.cpp"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_001154c0` | 1092 | 184200 |
| `FUN_001c0d30` | 3984 | 180148 |
| `FUN_001ce5a0` | 10556 | 162432 |
| `FUN_0027c0a8` | 980 | 142896 |
| `FUN_002947c8` | 1792 | 120500 |
| `FUN_00160d58` | 3588 | 61908 |
| `FUN_00334b58` | 1216 | 48916 |
| `FUN_001cccc8` | 140 | 39356 |
| `FUN_001e3708` | 136 | 39216 |
| `FUN_001df088` | 464 | 38976 |
| `FUN_003341f0` | 124 | 38828 |
| `FUN_00335578` | 508 | 38704 |
| `FUN_0032eee0` | 584 | 36680 |
| `FUN_0032ead8` | 792 | 35772 |
| `FUN_0032e748` | 872 | 34496 |
| `FUN_001c2160` | 2620 | 28416 |
| `FUN_0019d9b0` | 432 | 28256 |
| `FUN_00163408` | 6052 | 24012 |
| `FUN_001a9de8` | 212 | 23284 |
| `FUN_001d1a48` | 708 | 18940 |

## personagem

- `FUN_001c0d30`: Criação e inicialização do jogador (a atualização por quadro não foi identificada). Evidência: referencia "Create player @ %f,%f,%f" e "Done player init for player %d"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_001c0d30` | 3984 | 889056 |
| `FUN_001ce5a0` | 10556 | 162432 |
| `FUN_0027c0a8` | 980 | 142896 |
| `FUN_002947c8` | 1792 | 120500 |
| `FUN_00163408` | 6052 | 66940 |
| `FUN_00334b58` | 1216 | 60244 |
| `FUN_00165dd8` | 236 | 58116 |
| `FUN_00279340` | 716 | 57880 |
| `FUN_003341f0` | 124 | 50104 |
| `FUN_00258288` | 116 | 50060 |
| `FUN_00335578` | 508 | 49980 |
| `FUN_002561a0` | 848 | 43776 |
| `FUN_0019d9b0` | 432 | 42928 |
| `FUN_001cccc8` | 140 | 40700 |
| `FUN_001e3708` | 136 | 40560 |
| `FUN_001df088` | 464 | 40320 |
| `FUN_0032eee0` | 584 | 36680 |
| `FUN_0032ead8` | 792 | 35772 |
| `FUN_0032e748` | 872 | 34496 |
| `FUN_001c2160` | 2620 | 28416 |

## camera

- `FUN_001099e0`: Atualização da câmera (hipótese). Evidência: chamado pelo laço principal FUN_001171a8; referencia ">>>  CAMERA FIRST TIME  <<<"; chama FUN_0010b060, que chama FUN_0010c830 ("Camera Info: Failed to obtain target")
- `FUN_00109ca8`: Troca do modo de câmera. Evidência: referencia "set camera mode to %d"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00109ca8` | 260 | 62700 |
| `FUN_0015f3a0` | 260 | 62440 |
| `FUN_001a9de8` | 212 | 40664 |
| `FUN_001a84e8` | 3384 | 26316 |
| `FUN_001099e0` | 472 | 25636 |
| `FUN_0015dca0` | 104 | 17360 |
| `FUN_0019d8e0` | 68 | 14816 |
| `FUN_00323c80` | 8296 | 8296 |
| `FUN_0010b060` | 1448 | 7788 |
| `FUN_0015bbd8` | 2548 | 7280 |
| `FUN_00109f40` | 1024 | 4320 |
| `FUN_0019d928` | 136 | 3784 |
| `FUN_0019c7b8` | 176 | 3648 |
| `FUN_001bbe20` | 640 | 2776 |
| `FUN_0010b890` | 1148 | 2368 |
| `FUN_0010e608` | 852 | 2220 |
| `FUN_0010c830` | 1836 | 2204 |
| `FUN_003230d0` | 556 | 1980 |
| `FUN_0010a8f8` | 1892 | 1892 |
| `FUN_0015e1e0` | 652 | 1556 |

## render

- `FUN_00162070`: Desenho do mundo e do automapa pelo jogo (hipótese). Evidência: chamado só pelo laço principal; marcadores "gameDrawWorld" e "gameDrawAutoMap"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00162070` | 612 | 757036 |
| `FUN_001cccc8` | 140 | 427840 |
| `FUN_001e3708` | 136 | 427700 |
| `FUN_001df088` | 464 | 427460 |
| `FUN_001e4468` | 328 | 179092 |
| `FUN_001ce5a0` | 10556 | 178764 |
| `FUN_0027c0a8` | 980 | 149776 |
| `FUN_002947c8` | 1792 | 125220 |
| `FUN_00334b58` | 1216 | 84884 |
| `FUN_003341f0` | 124 | 74744 |
| `FUN_00335578` | 508 | 74620 |
| `FUN_00163408` | 6052 | 63504 |
| `FUN_00165dd8` | 236 | 54680 |
| `FUN_00279340` | 716 | 54444 |
| `FUN_00258288` | 116 | 43796 |
| `FUN_002561a0` | 848 | 37512 |
| `FUN_0032eee0` | 584 | 36680 |
| `FUN_0019d9b0` | 432 | 36664 |
| `FUN_0032ead8` | 792 | 35772 |
| `FUN_0032e748` | 872 | 34496 |

## audio

- `FUN_001a2cc8`: Inicialização do som do jogo. Evidência: referencia "Sound Init..." e "Error Initialising sound"
- `FUN_001a2690`: Atualização do som por quadro (hipótese). Evidência: chamado por FUN_001171a8 e FUN_00160d58; chama FUN_001a0cd8 ("soundFlushCommandBuffer(): Failed to transfer to IOP")
- `FUN_001a3750`: Tocar um som pelo nome. Evidência: referencia ">>>>  Playing sound '%s'" e "soundPlaySound() rejected"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_001a2690` | 392 | 710996 |
| `FUN_001a4b80` | 864 | 698548 |
| `FUN_001a1318` | 164 | 697496 |
| `FUN_001a0f88` | 260 | 696720 |
| `FUN_001a3508` | 140 | 696460 |
| `FUN_00176f38` | 316 | 696152 |
| `FUN_00176d48` | 372 | 695584 |
| `FUN_00176878` | 452 | 692508 |
| `FUN_00175520` | 864 | 691128 |
| `FUN_001752c0` | 596 | 689176 |
| `FUN_0032f908` | 384 | 624604 |
| `FUN_0032eee0` | 584 | 624084 |
| `FUN_0032ead8` | 792 | 620912 |
| `FUN_0032e748` | 872 | 619236 |
| `FUN_0032e650` | 204 | 568428 |
| `FUN_0033ce60` | 128 | 568224 |
| `FUN_00334b58` | 1216 | 561020 |
| `FUN_003341f0` | 124 | 550588 |
| `FUN_00335578` | 508 | 550464 |
| `FUN_00337a30` | 972 | 451020 |

## save

- `FUN_0031cf28`: Serviço de comandos do memory card (save e load). Evidência: referencia "BASLUS-21304", "slot%d.bin", "MU_LOADSUMMARY", "muSaveNew"
- `FUN_0019b298`: Tarefa de criação do save (hipótese). Evidência: referencia "Save Task: Create Save Game"; sem chamador por jal

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00334b58` | 1216 | 558404 |
| `FUN_003341f0` | 124 | 548264 |
| `FUN_00335578` | 508 | 548140 |
| `FUN_00337a30` | 972 | 454484 |
| `FUN_001cccc8` | 140 | 453220 |
| `FUN_001e3708` | 136 | 453080 |
| `FUN_001df088` | 464 | 452840 |
| `FUN_001e4468` | 328 | 179092 |
| `FUN_001ce5a0` | 10556 | 178764 |
| `FUN_0027c0a8` | 980 | 149776 |
| `FUN_002947c8` | 1792 | 125220 |
| `FUN_00163408` | 6052 | 66068 |
| `FUN_00165dd8` | 236 | 57244 |
| `FUN_00279340` | 716 | 57008 |
| `FUN_00258288` | 116 | 46360 |
| `FUN_002561a0` | 848 | 40076 |
| `FUN_0019d9b0` | 432 | 39228 |
| `FUN_0032eee0` | 584 | 36680 |
| `FUN_0032ead8` | 792 | 35772 |
| `FUN_0032e748` | 872 | 34496 |
