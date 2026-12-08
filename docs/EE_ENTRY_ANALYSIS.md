# Análise inicial da entrada EE

Alvo: `SLUS_213.04`, ELF EE da versão USA. A leitura estática usa o Ghidra no perfil R5900 e o `objdump` PS2DEV. O listing completo de `.text` foi gerado em `local-data/SLUS_213.04.text.disasm.txt` (arquivo local, ignorado pelo Git); a seção tem `0x29FFD8` bytes e o Ghidra encontrou 8.423 funções nela.

## Função de entrada

- ELF entry point: `0x0031BFB8`.
- Ghidra identifica a função `entry` nesse endereço. A próxima função identificada começa em `0x0031C1F8`, então a função tem `0x240` bytes até esse limite, conforme a análise atual do Ghidra.
- O início limpa registradores GPR, HI/LO, FPU e estado MMI do R5900 antes de chamar rotinas do sistema.
- O código inicializa a memória entre `0x003FA880` e `0x00716474`. Isso abrange `.sbss`, o alinhamento até `.bss` e a `.bss` até seu fim; o trecho principal usa stores quadword após alinhar o ponteiro.
- O startup calcula `gp = 0x003FECF0`, coincidindo com o endereço derivado no mapeamento de memória do RetroAchievements.
- Em seguida executa syscalls `0x3C` e `0x3D`, chama `0x00353E28`, `FlushCache` (`0x0034E6E0`), rotinas em `0x00346FC8` e `0x00376BE0`, habilita interrupções e chama `0x00117E68`; termina com salto para `0x00344848`.

Os nomes e significados das rotinas sem símbolo continuam hipóteses. Os endereços e instruções acima vêm do ELF e do disassembly; as funções chamadas ainda precisam ser classificadas antes de trocar nomes genéricos por nomes semânticos.

## Primeiro byte gate assembly

`decomp/asm/ee/entry.s` contém `entry` e o thunk `thunk_FUN_00354038`. Os arquivos `startup_support.s`, `startup_init.s`, `startup_later.s`, `startup_misc.s`, `startup_de.s`, `startup_big.s`, `startup_320.s`, `startup_321.s`, `startup_323.s`, `startup_325f.s`, `startup_326.s`, `startup_3263.s` e `startup_3263_ext.s` acrescentam funções delimitadas pelo Ghidra e fragmentos adjacentes. Gaps fora das funções ficam como palavras do ELF de referência, sem nome funcional. O linker script coloca cada seção na ordem original. Rode `.\tools\build_ee_entry.ps1` no PowerShell para montar, linkar, extrair e comparar contra o ELF. O script confere o SHA-256 do executável e falha se o tamanho ou qualquer byte diferir. Objetos e binários intermediários ficam em `local-data/build/ee-entry/`, ignorado pelo Git.

Resultado atual: **540.704 / 540.704 bytes iguais** em `0x0031BFB8..0x0039FFD7`, SHA-256 `738E28EA53DE5CAE4C82435BC537695CD387AFF5D47BB4BFA1FD59440FE934EB`. O intervalo cobre 2.765 funções identificadas pelo Ghidra e seções sem função atribuída preservadas como palavras literais. A função `FUN_00323c80` tem corpo em `0x00323C80..0x00323FFB` e `0x00325CB8..0x00325CE7`; a lacuna intermediária mantém os bytes do ELF. As funções seguintes estendem o gate até `0x0039FFD7`, fim da seção `.text` do ELF, preservando lacunas e corpos não contíguos como palavras do ELF entre seções de código. A fonte usa números explícitos para GPRs afetados pelos aliases O32/N32, inclusive `t0`–`t7`.

Isso fecha somente as funções e os fragmentos indicados, e comprova que PS2DEV GNU as/ld conseguem reproduzir esse intervalo com a fonte assembly reconstruída. Ainda não prova que sejam a toolchain original nem que outras funções/overlays/modules compilem com as mesmas opções. O próximo trabalho é ampliar o baseline EE por funções e manter cada intervalo coberto pelo mesmo tipo de byte gate. Pseudocódigo Ghidra de referência: `local-data/entry-pseudocode.c`.
