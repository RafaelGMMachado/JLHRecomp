typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0014ddb0(s32, s32, s32);                        /* extern */
s32 FUN_0014e6d8(s32, s32, s32, s32);                       /* extern */
extern s32 D_003FAAFC;

void FUN_0014efd0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    FUN_0014e6d8(arg0 - (FUN_0014ddb0(D_003FAAFC, arg2, arg3) >> 1), arg1, arg2, arg3);
}