typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern f32 D_003FAE08;
extern f32 D_003FAE0C;

void FUN_00179800(void *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = D_003FAE08 + (((*(f32 *)((char *)arg0 + 0x0)) * 0.25f) / 30.0f);
    *arg2 = D_003FAE0C + (((*(f32 *)((char *)arg0 + 0x4)) * 0.25f) / 30.0f);
}