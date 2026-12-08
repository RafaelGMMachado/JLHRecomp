typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_001d8800(s32);                                /* extern */
extern s32 D_003F736C;

void FUN_001e4b28(void *arg0) {
    (*(s32 *)((char *)arg0 + 0x1C)) = 0;
    (*(s32 *)((char *)arg0 + 0x4)) = (s32) D_003F736C;
    FUN_001d8800((*(s32 *)((char *)arg0 + 0x0)) + 0x568);
}