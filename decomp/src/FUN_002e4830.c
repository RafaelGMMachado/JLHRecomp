typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002cb4d0(void *a0);
void FUN_002e5ad0(void *a0);
s32 FUN_001a4038(s32);                                /* extern */

void FUN_002e4830(void *arg0) {
    s32 temp_a0;

    FUN_002e5ad0(arg0);
    temp_a0 = (*(s32 *)((char *)arg0 + 0x12F8));
    if (temp_a0 != -1) {
        FUN_001a4038(temp_a0);
        (*(s32 *)((char *)arg0 + 0x12F8)) = -1;
    }
    FUN_002cb4d0(arg0);
    (*(s32 *)((char *)arg0 + 0x490)) = 0;
    (*(s32 *)((char *)arg0 + 0x488)) = 6;
}