typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00327c50(s32);                                /* extern */
s32 FUN_00329640(s32);                                /* extern */

s32 FUN_0039fda8(s32 arg0) {
    FUN_00329640(arg0 + 4);
    FUN_00327c50(arg0 + 0x1C);
    return arg0;
}