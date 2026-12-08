typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0025a298(s32);                              /* extern */

s32 FUN_002abc20(s32 arg0, s32 arg1) {
    if (arg1 == FUN_0025a298(arg0 + 0x158)) {
        return 1;
    }
    return arg1 == FUN_0025a298(arg0 + 0x15C);
}