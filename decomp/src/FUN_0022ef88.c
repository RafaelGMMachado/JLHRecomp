typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_001f5ef0(void *, s32, s32 *, s32);                  /* extern */
extern s32 D_003F736C;
extern s32 D_003F8DE8;

void FUN_0022ef88(void *arg0) {
    void *temp_a1;

    temp_a1 = arg0 + 0x40;
    if ((*(s32 *)((char *)temp_a1 + 0xC)) < (D_003F736C - (*(s32 *)((char *)temp_a1 + 0x8)))) {
        FUN_001f5ef0(temp_a1, 3, &D_003F8DE8, 0x270F);
        (*(s32 *)((char *)arg0 + 0x58)) = (s32) D_003F736C;
    }
}