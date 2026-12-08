typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern volatile int D_003F72E0;
float FUN_0031c6e8(void);
s32 FUN_003459c0(f32);
void FUN_0031c6a0(void) {
    FUN_003459c0(((f32) D_003F72E0 * 16.666666f) + FUN_0031c6e8());
}