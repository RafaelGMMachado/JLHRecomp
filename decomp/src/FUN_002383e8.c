typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002388d0();                                   /* extern */
extern s32 D_003F736C;

void FUN_002383e8(void *arg0) {
    if (((*(s32 *)((char *)arg0 + 0x34)) - 1) < D_003F736C) {
        (*(s32 *)((char *)arg0 + 0x30)) = 3;
    }
    FUN_002388d0();
}