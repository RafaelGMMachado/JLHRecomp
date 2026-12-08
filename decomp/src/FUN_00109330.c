typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00108af8(s32, s32);                           /* extern */
s32 FUN_00108bc0(s32, s32);                           /* extern */
s32 FUN_00108be8(s32, s32);                           /* extern */
s32 FUN_00142bb0(s32);                                /* extern */

void FUN_00109330(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x1C;
    FUN_00142bb0(temp_s1);
    FUN_00108af8(arg0 + 0x44, temp_s1);
    FUN_00108be8(arg0, arg0 + 0x68);
    FUN_00108bc0(arg0, arg0 + 0x8C);
}