typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0011b3b8(s32, s32);                             /* extern */
s32 FUN_00174b78(s32);                                /* extern */
s32 FUN_0017b3b0(s32);                                /* extern */

void FUN_0039d840(s32 arg0, s32 arg1) {
    FUN_00174b78(arg0 + 0x10);
    FUN_00174b78(arg0 + 0xC);
    FUN_0011b3b8(arg0, 0);
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}