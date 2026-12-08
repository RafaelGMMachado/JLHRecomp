typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00108860(s32, s32, s32, s32);                 /* extern */
s32 FUN_0023a7c0(void *);                             /* extern */

void FUN_0023ae10(void *arg0) {
    s32 temp_a2;

    temp_a2 = (*(s32 *)((char *)arg0 + 0x38));
    if ((temp_a2 != 0) && (FUN_00108860((*(s32 *)((char *)arg0 + 0x10)) + 0xA8, (*(s32 *)((char *)arg0 + 0x48)), temp_a2, 1) == 0)) {
        (*(s32 *)((char *)arg0 + 0x38)) = 0;
        (*(s32 *)((char *)arg0 + 0x30)) = 2;
        (*(s32 *)((char *)arg0 + 0x18)) = 0;
    }
    FUN_0023a7c0(arg0);
}