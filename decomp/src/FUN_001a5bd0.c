typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_001a4038(s32);                                /* extern */

void FUN_001a5bd0(void *arg0) {
    s32 temp_a0;

    temp_a0 = (*(s32 *)((char *)arg0 + 0x40));
    if (temp_a0 != -1) {
        FUN_001a4038(temp_a0);
        (*(s32 *)((char *)arg0 + 0x40)) = -1;
    }
}