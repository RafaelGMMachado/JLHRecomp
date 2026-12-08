# Mapa de RAM e tipos dos dados

Referência externa (mapa feito para o RetroAchievements). Endereços são virtuais do EE, os mesmos
de `D_<endereço>`. Nomes e tipos são HIPÓTESES até um verificador determinístico confirmar;
`confirmado` quer dizer só "sem ressalva na origem". Os símbolos do projeto não são renomeados.

| Arquivo | Conteúdo |
|---|---|
| `ram_map.tsv` | endereço, tipo, nome, descrição, confiança, fonte |
| `actor_layout.tsv` | campos conhecidos do ator: deslocamento, tipo, nome, descrição |

Os TSV são gerados; não edite à mão.

```
python decomp/tools/import_ram_map.py            # relê local-data/ra-map (--source para outra pasta)
python decomp/tools/known_prototypes.py          # regrava decomp/include/known_functions.h
python decomp/tools/known_prototypes.py --report local-data/build/tooling/data_report.txt
```

Tipos e nomes dos campos do ator, e os nomes de endereços sem nota em inglês, são curados em
`import_ram_map.py`.

No cabeçalho, por símbolo `D_`: o `extern` dos `.c` casados vale primeiro; depois o mapa; por último
a dedução pelo conteúdo (`infer_data_types.py`), só a de confiança alta, marcada `deduzido`. Um
endereço no meio de um símbolo vira campo `f<deslocamento>` de `struct Ram_D_x` (sob
`#pragma pack(1)` se o símbolo começa em endereço desalinhado). O relatório lista conflitos,
sobreposições, endereços fora de qualquer símbolo (heap), todas as deduções com a confiança e as
structs locais que podem ser o ator (apenas sugestão).
