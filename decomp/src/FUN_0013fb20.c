typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_001a4038(s32);                                /* extern */

s32 FUN_0013fb20(void *arg0, void *arg1) {
    FUN_001a4038((*(s32 *)((char *)arg0 + 0x10)));
    (*(s32 *)((char *)arg0 + 0x10)) = (s32) (*(s32 *)((char *)arg1 + 0x10));
    (*(s32 *)((char *)arg1 + 0x10)) = -1;
    return 0;
}