typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00174bc8(s32 *, s32, s32);                      /* extern */
s32 FUN_00188fc8(s32);                              /* extern */
s32 FUN_00188fd0(s32, s32);                           /* extern */
extern s32 D_003FAF58;

void FUN_00183178(s32 arg0) {
    FUN_00174bc8(&D_003FAF58, arg0 + 0x20, arg0);
    FUN_00188fd0(arg0, FUN_00188fc8(arg0) | 0x200000);
}