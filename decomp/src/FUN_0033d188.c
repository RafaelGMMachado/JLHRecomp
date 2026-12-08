typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00331278(s32, s32);                             /* extern */
s32 FUN_003316c8(s32);                                /* extern */

void FUN_0033d188(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;

    temp_a0 = (*(s32 *)((char *)arg0 + 0x30));
    if (temp_a0 != 0) {
        FUN_003316c8(temp_a0);
        temp_a0_2 = (*(s32 *)((char *)arg0 + 0x30));
        if (temp_a0_2 != 0) {
            FUN_00331278(temp_a0_2, 3);
        }
        (*(s32 *)((char *)arg0 + 0x30)) = 0;
    }
}