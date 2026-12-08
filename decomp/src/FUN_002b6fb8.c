typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002b6fb8(void *arg0, void *arg1) {
    void *temp_a1;
    void *temp_v0;

    temp_v0 = arg0 + 4;
    temp_a1 = arg1 + 0x14;
    (*(f32 *)((char *)arg0 + 0x4)) = (f32) ((*(f32 *)((char *)arg0 + 0x4)) + (*(f32 *)((char *)arg1 + 0x14)));
    (*(f32 *)((char *)temp_v0 + 0x4)) = (f32) ((*(f32 *)((char *)temp_v0 + 0x4)) + (*(f32 *)((char *)temp_a1 + 0x4)));
    (*(f32 *)((char *)temp_v0 + 0x8)) = (f32) ((*(f32 *)((char *)temp_v0 + 0x8)) + (*(f32 *)((char *)temp_a1 + 0x8)));
}