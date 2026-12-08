/* Shim mínimo no lugar do stddef.h do GCC 2.95 (o pacote SN não traz os headers do GCC).
   Arquivo deste projeto, não faz parte do newlib. */
#ifndef _SHIM_STDDEF_H
#define _SHIM_STDDEF_H
typedef unsigned int size_t;
typedef int ptrdiff_t;
#ifndef __cplusplus
typedef int wchar_t;
#endif
typedef unsigned int wint_t;
#ifndef NULL
#define NULL ((void *)0)
#endif
#define offsetof(T, m) ((size_t)&((T *)0)->m)
#endif
