typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_001441b8(void *arg0, void *arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;

    temp_f1 = (*(f32 *)((char *)arg1 + 0x0));
    if (temp_f1 < (*(f32 *)((char *)arg0 + 0x0))) {
        (*(f32 *)((char *)arg0 + 0x0)) = temp_f1;
    }
    temp_f1_2 = (*(f32 *)((char *)arg1 + 0x4));
    if (temp_f1_2 < (*(f32 *)((char *)arg0 + 0x4))) {
        (*(f32 *)((char *)arg0 + 0x4)) = temp_f1_2;
    }
    temp_f1_3 = (*(f32 *)((char *)arg1 + 0x8));
    if (temp_f1_3 < (*(f32 *)((char *)arg0 + 0x8))) {
        (*(f32 *)((char *)arg0 + 0x8)) = temp_f1_3;
    }
    temp_f1_4 = (*(f32 *)((char *)arg1 + 0xC));
    if ((*(f32 *)((char *)arg0 + 0xC)) < temp_f1_4) {
        (*(f32 *)((char *)arg0 + 0xC)) = temp_f1_4;
    }
    temp_f1_5 = (*(f32 *)((char *)arg1 + 0x10));
    if ((*(f32 *)((char *)arg0 + 0x10)) < temp_f1_5) {
        (*(f32 *)((char *)arg0 + 0x10)) = temp_f1_5;
    }
    temp_f1_6 = (*(f32 *)((char *)arg1 + 0x14));
    if ((*(f32 *)((char *)arg0 + 0x14)) < temp_f1_6) {
        (*(f32 *)((char *)arg0 + 0x14)) = temp_f1_6;
    }
}