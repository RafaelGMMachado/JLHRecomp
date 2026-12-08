typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0011c298(s32, s32, s32);                      /* extern */
s32 FUN_0017b380(s32);                                /* extern */

s32 FUN_0011c250(s32 arg0, s32 arg1) {
    return FUN_0011c298(FUN_0017b380(0xC), arg0, arg1) != 0;
}