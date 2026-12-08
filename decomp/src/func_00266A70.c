typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 func_00266A70(void *arg0) {
    s32 temp_v1;
    s32 var_a0;

    temp_v1 = (*(s32 *)((char *)arg0 + 0xC));
    var_a0 = 0;
    if (((u32) (temp_v1 - 1) < 8U) || (temp_v1 == 0x13) || (temp_v1 == 0x14) || (temp_v1 == 0)) {
        var_a0 = 1;
    }
    return var_a0;
}