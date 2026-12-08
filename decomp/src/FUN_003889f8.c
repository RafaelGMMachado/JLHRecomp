typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00174b78(s32);                                /* extern */
s32 FUN_0017c7e8(s32);                                /* extern */

void FUN_003889f8(s32 arg0, s32 arg1) {
    FUN_00174b78(arg0 + 0x10);
    FUN_00174b78(arg0);
    if (arg1 & 1) {
        FUN_0017c7e8(arg0);
    }
}