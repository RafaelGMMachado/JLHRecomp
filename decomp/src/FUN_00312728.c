typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00312770();                                   /* extern */
s32 FUN_00312b28(void *);                             /* extern */

void FUN_00312728(void *arg0) {
    if ((*(s32 *)((char *)arg0 + 0xC)) != 0) {
        FUN_00312770();
    }
    if ((*(s32 *)((char *)arg0 + 0x8)) != 0) {
        FUN_00312b28(arg0);
    }
}