/*
 * Só para a checagem no host (decomp/tools/check_portability.py, via -include): neutraliza o
 * assembly específico do EE sem alterar os .c. Nunca é usado pelo build do jogo.
 */
#ifndef JLH_HOST_CHECK_H
#define JLH_HOST_CHECK_H

#define asm(...)
#define __asm__(...)
#define INCLUDE_ASM(...)
#define INCLUDE_RODATA(...)

#endif /* JLH_HOST_CHECK_H */
