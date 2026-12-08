typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017c808(s32);                                /* extern */

void FUN_0033f618(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;

    temp_a0 = (*(s32 *)((char *)arg0 + 0x98));
    if (temp_a0 != 0) {
        FUN_0017c808(temp_a0);
        (*(s32 *)((char *)arg0 + 0x98)) = 0;
    }
    temp_a0_2 = (*(s32 *)((char *)arg0 + 0xA0));
    if (temp_a0_2 != 0) {
        FUN_0017c808(temp_a0_2);
        (*(s32 *)((char *)arg0 + 0xA0)) = 0;
    }
    temp_a0_3 = (*(s32 *)((char *)arg0 + 0x94));
    if (temp_a0_3 != 0) {
        FUN_0017c808(temp_a0_3);
        (*(s32 *)((char *)arg0 + 0x94)) = 0;
    }
    temp_a0_4 = (*(s32 *)((char *)arg0 + 0x9C));
    if (temp_a0_4 != 0) {
        FUN_0017c808(temp_a0_4);
        (*(s32 *)((char *)arg0 + 0x9C)) = 0;
    }
    temp_a0_5 = (*(s32 *)((char *)arg0 + 0x90));
    if (temp_a0_5 != 0) {
        FUN_0017c808(temp_a0_5);
        (*(s32 *)((char *)arg0 + 0x90)) = 0;
    }
}