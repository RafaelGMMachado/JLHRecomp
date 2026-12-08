typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s16 FUN_001f8188(void *arg0, s32 arg1) {
    s16 var_v0;

    if (arg1 <= 0) {
        return -0x4000;
    }
    var_v0 = ((s32) (arg1 + 1) >> 1) * ((s16) (*(s32 *)((char *)arg0 + 0x8)) / (s32) (*(s32 *)((char *)arg0 + 0x0)));
    if (!(arg1 & 1)) {
        var_v0 *= -1;
    }
    return (s16) (var_v0 - 0x4000);
}