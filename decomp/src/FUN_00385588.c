typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00385588(void *arg0, u32 arg1) {
    s32 temp_v0;
    u32 temp_v1;
    u32 var_a1;
    void *temp_v0_2;

    var_a1 = arg1;
    temp_v1 = (*(s32 *)((char *)arg0 + 0x4));
    if (var_a1 >= temp_v1) {
        return 0;
    }
    if (var_a1 < (u32) (temp_v1 - 1)) {
        do {
            temp_v0 = var_a1 * 4;
            var_a1 += 1;
            temp_v0_2 = temp_v0 + (*(s32 *)((char *)arg0 + 0x0));
            (*(s32 *)((char *)temp_v0_2 + 0x0)) = (s32) (*(s32 *)((char *)temp_v0_2 + 0x4));
        } while (var_a1 < (u32) ((*(s32 *)((char *)arg0 + 0x4)) - 1));
    }
    (*(s32 *)((char *)arg0 + 0x4)) = (u32) ((*(s32 *)((char *)arg0 + 0x4)) - 1);
    return 1;
}