typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003FAF90[];
void FUN_00189f80(s32 arg0, s32 arg1) {
    s8 *temp_a0;
    s8 *temp_a1;
    s8 temp_v1;

    temp_a1 = &D_003FAF90[arg1];
    temp_a0 = &D_003FAF90[arg0];
    temp_v1 = *temp_a1;
    *temp_a1 = (s8) (u8) *temp_a0;
    *temp_a0 = temp_v1;
}