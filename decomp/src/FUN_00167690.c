typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017b3b0(void *);                             /* extern */
s32 FUN_0017b458(s32);                                /* extern */

void FUN_00167690(void *arg0, s32 arg1) {
    FUN_0017b458((*(s32 *)((char *)arg0 + 0x14)));
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}