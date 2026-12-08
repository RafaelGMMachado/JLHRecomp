typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_001f81e8();                                   /* extern */
s32 FUN_001f8510(void *);                             /* extern */

void FUN_001f7ed0(void *arg0) {
    if ((*(s32 *)((char *)arg0 + 0x18)) & 1) {
        FUN_001f81e8();
    }
    if ((*(s32 *)((char *)arg0 + 0x18)) & 2) {
        FUN_001f8510(arg0);
    }
}