typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017c7e8(s32 *);                              /* extern */
s32 FUN_0017c808(s32);                                /* extern */

void FUN_0033d2b8(s32 *arg0, s32 arg1) {
    s32 temp_a0;

    temp_a0 = *arg0;
    if (temp_a0 != 0) {
        FUN_0017c808(temp_a0);
        *arg0 = 0;
    }
    if (arg1 & 1) {
        FUN_0017c7e8(arg0);
    }
}