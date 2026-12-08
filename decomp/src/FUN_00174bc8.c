typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void *FUN_001748d8();                               /* extern */
s32 FUN_00174928(s32, void *);                        /* extern */

void *FUN_00174bc8(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_s0;
    void *temp_s1;

    temp_s0 = FUN_001748d8();
    temp_s1 = FUN_001748d8();
    FUN_00174928(arg0, temp_s0);
    FUN_00174928(arg1, temp_s1);
    (*(s32 *)((char *)temp_s0 + 0xC)) = arg2;
    (*(s32 *)((char *)temp_s1 + 0xC)) = 0;
    (*(s32 *)((char *)temp_s0 + 0x8)) = temp_s1;
    (*(s32 *)((char *)temp_s1 + 0x8)) = temp_s0;
    return temp_s0;
}