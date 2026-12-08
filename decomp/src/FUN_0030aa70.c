typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0030aa70(s32 arg0, s32 arg1) {
    if (arg0 > 0) {
        return arg0 % arg1;
    }
    return (s32) (arg1 - ((s32) -arg0 % arg1)) % arg1;
}