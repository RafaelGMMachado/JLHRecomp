typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00188fc8(s32);                              /* extern */
s32 FUN_0025a200(s32, s32);                           /* extern */

void FUN_002028f8(s32 arg0, s32 arg1) {
    if ((arg1 != 0) && (FUN_00188fc8(arg1) & 0x100000)) {
        FUN_0025a200(arg0 + 0x34, 0);
        return;
    }
    FUN_0025a200(arg0 + 0x34, arg1);
}