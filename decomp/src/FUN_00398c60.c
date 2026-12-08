typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017b3b0(s32);                                /* extern */
s32 FUN_002bf190(s32, s32);                             /* extern */
s32 FUN_002c0090(s32, s32);                             /* extern */

void FUN_00398c60(s32 arg0, s32 arg1) {
    FUN_002bf190(arg0 + 0x98, 2);
    FUN_002c0090(arg0, 0);
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}