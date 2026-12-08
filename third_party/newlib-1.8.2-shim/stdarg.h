/* Shim mínimo no lugar do stdarg.h do GCC 2.95 para o R5900 (EABI, float de precisão simples):
   va_list é um ponteiro para a área de registradores salvos, com um espaço de 8 bytes por argumento.
   O GCC 2.95 não tem __builtin_va_list. Arquivo deste projeto, não faz parte do newlib. */
#ifndef __GNUC_VA_LIST
#define __GNUC_VA_LIST
typedef char *__gnuc_va_list;
#endif

/* stdio.h pede só o tipo interno (__need___va_list). */
#ifdef __need___va_list
#undef __need___va_list
#else
#ifndef _SHIM_STDARG_H
#define _SHIM_STDARG_H
typedef __gnuc_va_list va_list;
#define va_start(ap, last) \
  (ap = (__gnuc_va_list) __builtin_next_arg (last) \
        - (__builtin_args_info (2) >= 8 ? 0 : (8 - __builtin_args_info (2)) * 8))
#define va_end(ap) ((void) 0)
#define va_arg(ap, type) (*(type *) (void *) ((ap += 8) - 8))
#endif
#endif
