typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0016b870(void *, s32, s32, s32);                    /* extern */
s32 FUN_0016ba20(void *, s32);                          /* extern */

s32 FUN_0016eb30(void *arg0, u32 arg1) {
    if (arg1 >= 8U) {
        return 0;
    }
    (*(s32 *)((char *)arg0 + 0x534)) = arg1;
    if (arg1 == 5) {
        FUN_0016b870(arg0, 0x5F, 0x54, 0x26);
    } else {
        FUN_0016b870(arg0, 0x43, 0x5B, 0x66);
    }
    switch (arg1) {                                 /* irregular */
    case 5:
        FUN_0016ba20(arg0, 0x41);
        break;
    case 6:
        FUN_0016ba20(arg0, 0x50);
        break;
    default:
        FUN_0016ba20(arg0, 0x80);
        break;
    }
    return 1;
}