typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_001c5478(s32, s32, s32, s32);                       /* extern */
s32 FUN_001ca4f0(s32);                              /* extern */

void FUN_001e5cc8(s32 *arg0, s32 arg1) {
    if ((FUN_001ca4f0(*arg0) == 1) || (FUN_001ca4f0(*arg0) == 4)) {
        FUN_001c5478(*arg0, 6, arg1, 0);
        return;
    }
    FUN_001c5478(*arg0, 0, arg1, 0);
}