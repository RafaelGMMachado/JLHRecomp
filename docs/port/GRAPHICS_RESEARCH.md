# Caminho gráfico do JLH para o port (GS/GIF/VIF/VU1)

Estado em 2026-12-08. Pesquisa estática sobre o asm versionado do ELF (`decomp/asm/`); nenhum dump real do GS foi gravado ainda.

**Resposta preliminar (HIPÓTESE, confiança média):** traduzir o GS para a GPU do PC é viável, mas não basta. O jogo monta pacotes VIF1 e usa microcódigo VU1 que gera pacotes GIF, então o port precisa de GS **e** de VIF1/VU1. O protótipo proposto mede só o lado GS.

Números desta seção vêm de [`gfx_census.tsv`](gfx_census.tsv), gerado por:

```
python tools/gfx_census.py            # --asm, --census, --closure, --blockers, --out
```

## 1. Censo do caminho gráfico

### 1.1 Microcódigo na `.vutext`

FATO: a seção `.vutext` (`0x0039FFE0`) é formada por três cadeias DMA com `VIF MPG`, com o início e o número de instruções abaixo. HIPÓTESE: as colunas "Entradas na tabela" e `XGKICK` dependem das constantes de codificação VU em `tools/gfx_census.py` (tiradas da documentação pública, ps2tek, e não conferidas nesta tarefa); confirmar desmontando o bloco B com um desmontador VU independente.

<!-- tsv:blocos -->
| Bloco | Início | Instruções | Bytes de código | Entradas na tabela | `XGKICK` |
|---|---|---|---|---|---|
| A | `0x0039FFE0` | 77 | 616 | 3 | 0 |
| B | `0x003A0260` | 1868 | 14944 | 32 | 18 |
| C | `0x003A3D20` | 495 | 3960 | 0 | 0 |

- Envio: `FUN_00146298` manda o bloco B pelo canal DMA 1 (VIF1, portanto VU1) e o bloco A pelo canal 0 (VIF0, VU0); os canais são obtidos em `FUN_00146208`. `FUN_0031a268` (já em C) reenvia o bloco A e `FUN_0031a200` envia o bloco C, ambas no canal 0.
- O bloco B abre com uma tabela de despacho de 38 posições de 2 instruções, 32 delas com desvio. São **32 pontos de entrada**, não 32 programas independentes. As posições sem desvio têm trabalho só na metade superior ou estão vazias; se alguma também é chamada por `MSCAL`, o número de entradas é maior (HIPÓTESE; confirmar pelos operandos de `MSCAL`).
- `XGKICK` é o envio VU1 → GS (PATH1): 18 instruções, todas no bloco B.

### 1.2 Outras fontes de microcódigo e de pacotes

- FATO: a string `vu1floor.bin` é usada em `0x0014B62C` e `0x0014C188`. HIPÓTESE (alta): há microcódigo VU1 fora do ELF, nos arquivos de dados.
- FATO: a constante `0x4A000000` (`MPG`) aparece em `0x0014C1E8`, `0x00178928` e `0x0018F91C`. HIPÓTESE (média): o jogo monta uploads de microcódigo em tempo de execução.
- FATO: 31 chamadas VU0 em modo micro a partir do EE (`vcallms`/`vcallmsr`), todas em `game`.

### 1.3 Funções de DMA do SDK

Papéis lidos do código; os nomes da biblioteca são HIPÓTESES.

| Função | Comportamento observado | Papel |
|---|---|---|
| `FUN_0034a540` | índice menor que 10 → ponteiro da tabela `D_003AB9C0` (10 bases de canal, `0x10008000`...) | obter canal (0 = VIF0, 1 = VIF1, 2 = GIF) |
| `FUN_0034a828` | grava `TADR` e liga `CHCR` com `0x105` | enviar cadeia |
| `FUN_0034a890` | grava `MADR` e `QWC` e liga `CHCR` com `0x101` | enviar bloco normal |

### 1.4 Locais no código, por origem

Contagem estática por local. As linhas `vif_*` são heurísticas (um `lui` com a mesma metade alta que não seja VIF também conta); as de registradores só veem endereços montados por `lui`, não os que chegam por ponteiro.

<!-- tsv:totais -->
| Categoria | game | sdk | middleware |
|---|---|---|---|
| `vif_mscal` | 45 | 0 | 0 |
| `vif_direct` | 46 | 0 | 3 |
| `vif_mpg` | 3 | 0 | 0 |
| `vu_upload_ref` | 4 | 0 | 0 |
| `vu0_vcallms` | 27 | 0 | 0 |
| `vu0_vcallmsr` | 4 | 0 | 0 |
| `chamada_dma_canal` | 8 | 0 | 0 |
| `chamada_dma_cadeia` | 7 | 0 | 0 |
| `chamada_dma_normal` | 2 | 0 | 0 |
| `dma0_vif0` | 11 | 0 | 0 |
| `dma1_vif1` | 7 | 1 | 0 |
| `dma2_gif` | 5 | 1 | 0 |
| `reg_vif0` | 2 | 0 | 0 |
| `reg_vif1` | 1 | 3 | 0 |
| `reg_gif` | 1 | 2 | 0 |
| `fifo_vif` | 0 | 1 | 0 |
| `reg_gs_priv` | 28 | 13 | 0 |

### 1.5 PATH1, PATH2 e PATH3

HIPÓTESE (contagens heurísticas, ver 1.4; confirmar com os bytes por PATH dos dumps):

- **PATH1** (VU1 `XGKICK`): 45 constantes `MSCAL` no jogo e 18 `XGKICK` no bloco B.
- **PATH2** (VIF `DIRECT`): 49 constantes `DIRECT`; as três de `middleware` estão em `FUN_0035d198` e `FUN_0035d6d8` (faixa Bink).
- **PATH3** (DMA canal 2): `FUN_0011a5a8` (liga o canal em `0x0011AC30`, e também opera o canal 1), `FUN_003197c0` (espera o canal 2 em `0x00319878` e envia cadeia; aparenta ser o vídeo), `FUN_00147768` e `FUN_001481d8` (envio normal).

**A proporção do desenho por PATH não sai da análise estática.** Ela sai dos dumps (`tools/gsdump_stats.py`, bytes por PATH).

### 1.6 Funções que montam ou enviam pacotes e o fechamento

Linhas `funcao` e `resumo` do TSV. Entram as funções com algum local das categorias acima, exceto `reg_gs_priv` e `vu0_*`.

<!-- tsv:resumo -->
| Origem | Funções | Bytes | Em C | Em asm na raiz `render` | Bytes delas |
|---|---|---|---|---|---|
| game | 51 | 82356 | 1 | 28 | 51428 |
| middleware | 2 | 4904 | 0 | 0 | 0 |
| sdk | 2 | 296 | 0 | 0 | 0 |

- A raiz `render` (`FUN_00162070`, [`../progress/CLOSURE.md`](../progress/CLOSURE.md)) tem 805484 bytes, 6,0% em C na data desta pesquisa.
- Só 1 das 51 funções `game` que montam pacotes está em C. `middleware` e `sdk` o port substitui.
- Das funções de envio em `render`, a que mais bytes bloqueia em [`../progress/blockers.tsv`](../progress/blockers.tsv) é `FUN_001ce5a0`. O valor por função está na linha `funcao` do TSV.
- `blockers.tsv` só lista funções em asm, e a alcançabilidade inclui arestas indiretas (aproximação por excesso).

## 2. Dumps do GS do PCSX2 (`.gs`)

### 2.1 Formato

Descrição obtida da leitura do código atual do PCSX2, sem copiar código (fontes: `pcsx2/GS/GSDump.cpp`, `GSDump.h`, `GSState.cpp`, `GSLzma.cpp`, `pcsx2/GSDumpReplayer.cpp` no repositório PCSX2/pcsx2, ramo master, e o guia "How to Create a GS Dump" da wiki do PCSX2). **Ainda não conferida contra um dump real.** Tudo little-endian.

| Parte | Conteúdo |
|---|---|
| Início | `u32 0xFFFFFFFF`, `u32 header_size` |
| Cabeçalho | 9 `u32`: `state_version`, `state_size`, `serial_offset`, `serial_size`, `crc`, largura, altura, offset e tamanho do screenshot. Os offsets partem do byte 8 |
| Estado | começa em `8 + header_size`, com `state_size` bytes: registradores do GS, os 2 contextos, VRAM, 4 caminhos GIF, `q` |
| Registradores privilegiados | 8192 bytes |
| Pacotes | id `u8`: 0 Transfer (`u8` path, `u32` tamanho, dados); 1 VSync (`u8`); 2 ReadFIFO (`u32`); 3 Registers (8192 bytes) |

- Path do Transfer: 0 = PATH1 antigo, 1 = PATH2, 2 = PATH3, 3 = PATH1.
- Compressão: nenhuma, `.xz` ou `.zst`.
- **O dump não contém VIF nem VU1**: é capturado já no nível GIF.

HIPÓTESES a validar no primeiro dump real:

| Hipótese | Como validar |
|---|---|
| A VRAM começa em `state_size − 84 − 4 MiB` | o upload decodificado deve dar uma imagem reconhecível |
| A VRAM é a memória local crua (swizzled) | mesmo teste |
| O menu usa um subconjunto pequeno do GS (sprites, PSMCT32/T8/T4) | `tools/gsdump_stats.py` |
| O atalho de dump é Shift+F8 (fontes antigas) | conferir em Settings > Hotkeys |

### 2.2 Como gravar (para o usuário)

1. No PCSX2, em Settings > Hotkeys, procurar "GS Dump" e conferir o atalho de "Save Single Frame GS Dump".
2. Nas opções de gráficos, escolher compressão de dump `xz` ou nenhuma (`zst` não é lido).
3. Usar renderizador por software e resolução nativa, para a captura de referência.
4. No menu principal, parado, salvar um dump de um frame e um screenshot PNG. Opcional: um segundo dump dentro de uma fase.
5. Copiar para `local-data/gs-dumps/`. Os arquivos contêm assets do jogo e **nunca vão para o git**.

Depois:

```
python tools/gsdump.py local-data/gs-dumps/<arquivo>.gs.xz
python tools/gsdump_stats.py local-data/gs-dumps/<arquivo>.gs.xz   # --json
python -m unittest tests.test_gsdump                               # JLH_GS_DUMPS=<pasta> se estiver em outro lugar
```

### 2.3 Limites das ferramentas

- `gsdump.py` só lê. Recusa `.zst`, o formato antigo, o path 0, ids desconhecidos e arquivo truncado.
- `gsdump_stats.py` não decodifica o estado inicial: primitivas desenhadas antes de um registrador ser escrito dentro do dump aparecem como `desconhecido`, `PRMODECONT` é assumido 1, e um pacote GIF iniciado antes do dump seria lido errado (aparece em geral como `incompleto` ou registradores estranhos).
- "Framebuffer como textura" compara só o endereço base (`TBP0` igual ao início de um `FRAME` desenhado no dump). Não vê leitura do meio do buffer, nem buffer não redesenhado no frame, e pode acusar memória reutilizada.
- O layout de GIFtag e registradores segue a documentação pública da comunidade (ps2tek), escrito de memória pelo executor e **a conferir** com o primeiro dump real.

### 2.4 Licença

O PCSX2 é GPL-3.0+. O leitor é código nosso, escrito a partir da tabela acima; nenhum código do PCSX2 foi aberto na implementação nem copiado. Não usar manuais ou SDK da Sony nem material vazado.

## 3. Arquitetura do `port/graphics`

| Opção | Prós | Contras |
|---|---|---|
| **(a)** Traduzir o GS para a GPU | Independe do decomp das funções de desenho; testável já com dumps | Framebuffer como textura, alpha de destino e reinterpretação de formatos são difíceis; sozinha não executa o VU1 |
| **(b)** Interpretar ou recompilar o VU1 (e VIF1) | Fiel; o conjunto é finito (bloco B e `vu1floor.bin`, mais o que `MPG` montado em execução revelar) | Flags e temporização do VU exigem cuidado; não é testável só com `.gs` |
| **(c)** Renderizador novo acima do jogo | Melhor qualidade e liberdade (widescreen, resolução) | Exige as funções de desenho em C; custo preso ao fechamento do subsistema (seção 1.6) |

**Recomendação:** (a) + (b), com interpretador VU1 primeiro e substituição nativa por ponto de entrada depois, se valer a pena. (c) fica como evolução por tela. (a) + (b) também precisam que o código que monta os pacotes rode no PC (em C, ou emulando o EE), e hoje quase nada dele está em C.

## 4. Protótipo (só a opção (a))

Alvo inicial: uma tela de menu.

- Ferramentas (feitas): censo, leitor de dump e estatísticas em Python, só com a biblioteca padrão.
- Próxima tarefa, em `port/graphics/`: C++20, núcleo GS (memória, estado, lista de desenho) separado do backend; backend D3D11 offscreen com WARP nos testes.

| Passo | Conteúdo |
|---|---|
| 5 | **Decisão humana:** gravar os dumps, rodar as estatísticas, registrar aqui e confirmar o escopo |
| 6 | Toolchain (`zig c++` ou Build Tools + CMake) e memória do GS: endereçamento, upload e CLUT dos formatos vistos |
| 7 | GIF → registradores → vertex kick → lista de desenho |
| 8 | Backend D3D11; saída em PPM; recurso não suportado é contado e relatado |
| 9 | `tools/gs_compare.py`: saída contra a captura de referência |

**Critério de sucesso do replay:** ≥ 95% dos pixels a até ±8 por canal da referência, nenhuma primitiva descartada sem registro e duas execuções em WARP com saída idêntica.

**Estimativa grosseira (sem histórico):** passos 6–9 em 5–10 dias, conforme o que o passo 5 revelar.

## 5. Riscos

- **Maior risco não coberto:** VIF1/VU1. Um bom replay não prova que o port desenha. Próximo spike: capturar a entrada do VIF1 e executar o bloco B.
- Tabelas de swizzle podem estar mal documentadas em fontes públicas; um erro aparece como textura embaralhada.
- O formato `.gs` muda entre versões do PCSX2; o leitor só registra `state_version` (ainda não há lista de versões aceitas para validar); um layout diferente aparece como erro de tamanho/truncamento ou pacote desconhecido.
- A referência do PCSX2 pode ter deinterlace, escala ou recorte; ajustar a captura antes de relaxar o limiar.
- O menu usa o player SWF e pode ter vídeo Bink ao fundo: bom primeiro alvo, mas não representa o desenho 3D.

## 6. PS2Recomp como referência

[PS2Recomp](https://github.com/ran-j/PS2Recomp) (GPL-3.0) recompila o ELF inteiro para C++ e tem um runtime próprio: GS só em software, VU1 interpretado e módulos IRX originais executados no IOP. O código dele não pode ser copiado para este repositório, porque o JLH será publicado e a licença o contaminaria. Serve de três formas:

- **Oráculo do VU1:** rodar o JLH no runtime dele, capturar a entrada do VIF1 (DMA canal 1) e comparar a saída do nosso interpretador do bloco B (`0x003A0260`, 1868 instruções, 32 entradas) com a dele. Fecha o risco da seção 5 sem depender do decomp das funções de desenho.
- **Captura do VIF1:** a mesma execução gera os pacotes que montam a lista de desenho, um complemento dos dumps `.gs`, que só mostram o lado GS.
- **Rede de segurança:** recompilação total do que não for decompilado (Bink, Seidel, restos), caso o fechamento de algum subsistema não chegue a 100%.

Só se comparam resultados (pacotes, registradores, imagens); a implementação daqui é escrita a partir da documentação pública.
