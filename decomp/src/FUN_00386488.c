typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00148758(s32);                              /* extern */

s32 FUN_00386488(s32 *arg0) {
    s32 temp_s0;
    s32 temp_v1;

    temp_v1 = *arg0;
    if (temp_v1 & 1) {
        *arg0 = temp_v1 + 1;
    }
    temp_s0 = *arg0;
    *arg0 += (FUN_00148758(temp_s0) + 1) * 2;
    return temp_s0;
}