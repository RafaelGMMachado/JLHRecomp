typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002f6498(void *arg0) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_a1 = (*(s32 *)((char *)arg0 + 0x4B8));
    (*(s32 *)((char *)arg0 + 0x490)) = (s32) ((*(s32 *)((char *)arg0 + 0x490)) + 1);
    (*(s32 *)((char *)arg0 + 0x494)) = (s32) ((*(s32 *)((char *)arg0 + 0x494)) + 1);
    if (temp_a1 > 0) {
        (*(s32 *)((char *)arg0 + 0x4B8)) = (s32) (temp_a1 - 1);
    }
    temp_v0 = (*(s32 *)((char *)arg0 + 0x4BC));
    if (temp_v0 > 0) {
        (*(s32 *)((char *)arg0 + 0x4BC)) = (s32) (temp_v0 - 1);
    }
    temp_v0_2 = (*(s32 *)((char *)arg0 + 0x4C0));
    if (temp_v0_2 > 0) {
        (*(s32 *)((char *)arg0 + 0x4C0)) = (s32) (temp_v0_2 - 1);
    }
}