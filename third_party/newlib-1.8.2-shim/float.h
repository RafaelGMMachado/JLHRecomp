/* Shim mínimo no lugar do float.h do GCC 2.95 (IEEE 754, double de 64 bits).
   Arquivo deste projeto, não faz parte do newlib. */
#ifndef _SHIM_FLOAT_H
#define _SHIM_FLOAT_H
#define FLT_RADIX 2
#define FLT_ROUNDS 1
#define FLT_MANT_DIG 24
#define FLT_DIG 6
#define DBL_MANT_DIG 53
#define DBL_DIG 15
#define DBL_MIN_EXP (-1021)
#define DBL_MIN_10_EXP (-307)
#define DBL_MAX_EXP 1024
#define DBL_MAX_10_EXP 308
#endif
