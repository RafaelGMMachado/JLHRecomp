typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017c7e8(s32);                                /* extern */
s32 FUN_0017c808(s32);                                /* extern */

void FUN_0033b238(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;

    temp_a0 = (*(s32 *)((char *)arg0 + 0x0));
    if (temp_a0 != 0) {
        FUN_0017c7e8(temp_a0);
        (*(s32 *)((char *)arg0 + 0x0)) = 0;
    }
    temp_a0_2 = (*(s32 *)((char *)arg0 + 0x4));
    if (temp_a0_2 != 0) {
        FUN_0017c7e8(temp_a0_2);
        (*(s32 *)((char *)arg0 + 0x4)) = 0;
    }
    temp_a0_3 = (*(s32 *)((char *)arg0 + 0x8));
    if (temp_a0_3 != 0) {
        FUN_0017c7e8(temp_a0_3);
        (*(s32 *)((char *)arg0 + 0x8)) = 0;
    }
    temp_a0_4 = (*(s32 *)((char *)arg0 + 0xC));
    if (temp_a0_4 != 0) {
        FUN_0017c7e8(temp_a0_4);
        (*(s32 *)((char *)arg0 + 0xC)) = 0;
    }
    temp_a0_5 = (*(s32 *)((char *)arg0 + 0x10));
    if (temp_a0_5 != 0) {
        FUN_0017c7e8(temp_a0_5);
        (*(s32 *)((char *)arg0 + 0x10)) = 0;
    }
    temp_a0_6 = (*(s32 *)((char *)arg0 + 0x14));
    if (temp_a0_6 != 0) {
        FUN_0017c7e8(temp_a0_6);
        (*(s32 *)((char *)arg0 + 0x14)) = 0;
    }
    temp_a0_7 = (*(s32 *)((char *)arg0 + 0x18));
    if (temp_a0_7 != 0) {
        FUN_0017c808(temp_a0_7);
        (*(s32 *)((char *)arg0 + 0x18)) = 0;
    }
}