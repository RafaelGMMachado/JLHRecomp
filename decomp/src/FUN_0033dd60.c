typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017c7a0(s32);                              /* extern */
s32 FUN_0017c808(s32);                                /* extern */
s32 FUN_003750c0(s32, s32);                           /* extern */
u32 FUN_003751d8(s32);                              /* extern */

void FUN_0033dd60(void *arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    u32 temp_s0;

    if (arg1 != 0) {
        temp_a0 = (*(s32 *)((char *)arg0 + 0x90));
        if (temp_a0 != 0) {
            temp_s0 = FUN_003751d8(temp_a0) + 1;
            if (temp_s0 < FUN_003751d8(arg1)) {
                temp_a0_2 = (*(s32 *)((char *)arg0 + 0x90));
                if (temp_a0_2 != 0) {
                    FUN_0017c808(temp_a0_2);
                }
            }
        }
        temp_v0 = FUN_0017c7a0(FUN_003751d8(arg1) + 1);
        (*(s32 *)((char *)arg0 + 0x90)) = temp_v0;
        FUN_003750c0(temp_v0, arg1);
    }
}