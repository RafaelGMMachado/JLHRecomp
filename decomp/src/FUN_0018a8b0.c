typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
f32 FUN_0018a8b0(f32 arg0) {
    if (fabsf(arg0) <= 0.3f) {
        return 0.0f;
    }
    if (arg0 > 0.0f) {
        return (arg0 - 0.3f) * 1.4285715f;
    }
    return (arg0 + 0.3f) * 1.4285715f;
}