typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_001f5ef0(void *, s32, s32 *, s32);                  /* extern */
extern s32 D_003DDD30;
extern s32 D_003F736C;

void FUN_00228998(void *arg0) {
    void *temp_a1;

    temp_a1 = arg0 + 0x30;
    if ((*(s32 *)((char *)temp_a1 + 0xC)) < (D_003F736C - (*(s32 *)((char *)temp_a1 + 0x8)))) {
        FUN_001f5ef0(temp_a1, 2, &D_003DDD30, 2);
        (*(s32 *)((char *)arg0 + 0x18)) = 0;
    }
}