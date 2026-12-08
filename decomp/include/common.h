/*
 * Tipos de tamanho fixo e checagens de layout, válidos no ee-gcc 2.95 (EE, `long` de 64 bits)
 * e em compiladores do host. Só typedefs e macros: incluir este header não gera nenhum byte.
 * Em decomp/src use o caminho relativo: #include "../include/common.h" (ver docs/PORTABILITY.md).
 */
#ifndef JLH_COMMON_H
#define JLH_COMMON_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#if defined(__mips__) || defined(__mips) || defined(_R5900)
typedef long s64; /* ee-gcc: o mesmo tipo que o C já casado usa */
typedef unsigned long u64;
#else
#ifdef __GNUC__
__extension__ typedef long long s64;
__extension__ typedef unsigned long long u64;
#else
typedef long long s64;
typedef unsigned long long u64;
#endif
#endif

typedef float f32;
typedef double f64;

/* Falha de compilação = "array com tamanho negativo". `name` tem que ser único na unidade. */
#define JLH_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]

#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 4)
#define JLH_OFFSETOF(type, member) __builtin_offsetof(type, member)
#elif defined(_MSC_VER)
#include <stddef.h>
#define JLH_OFFSETOF(type, member) offsetof(type, member)
#else
#define JLH_OFFSETOF(type, member) ((unsigned int)&(((type *)0)->member))
#endif

/* `type` é o nome de um typedef (um identificador só). */
#define JLH_ASSERT_OFFSET(type, member, offset) \
    JLH_STATIC_ASSERT(JLH_OFFSETOF(type, member) == (offset), type##_offset_of_##member)
#define JLH_ASSERT_SIZE(type, size) JLH_STATIC_ASSERT(sizeof(type) == (size), type##_size_check)

JLH_STATIC_ASSERT(sizeof(s8) == 1 && sizeof(s16) == 2 && sizeof(s32) == 4 && sizeof(s64) == 8, jlh_int_sizes);
JLH_STATIC_ASSERT(sizeof(f32) == 4 && sizeof(f64) == 8, jlh_float_sizes);

#endif /* JLH_COMMON_H */
