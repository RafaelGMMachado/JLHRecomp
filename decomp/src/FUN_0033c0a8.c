typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_003459c0(f32);                              /* extern */

void FUN_0033c0a8(void *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = FUN_003459c0((*(f32 *)((char *)arg0 + 0x84)) - (*(f32 *)((char *)arg0 + 0x80)));
    *arg2 = FUN_003459c0((*(f32 *)((char *)arg0 + 0x8C)) - (*(f32 *)((char *)arg0 + 0x88)));
}