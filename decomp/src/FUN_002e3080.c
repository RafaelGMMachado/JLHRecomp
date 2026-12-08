typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern unsigned int D_003F7278;
void FUN_002cac98(void *a0);
void FUN_002cc230(void *, int);
void FUN_002e5860(void *);
s32 FUN_002e3198(void *, u32);                        /* extern */
s32 FUN_002e31f0(void *, u32);                        /* extern */

void FUN_002e3080(void *arg0) {
    u32 temp_a1;

    FUN_002e5860(arg0);
    (*(s32 *)((char *)arg0 + 0x490)) = 0;
    (*(s32 *)((char *)arg0 + 0x488)) = 3;
    FUN_002cac98(arg0);
    temp_a1 = (D_003F7278 * 0x19660D) + 0x3C6EF35F;
    D_003F7278 = temp_a1;
    if ((s32) ((u32) (temp_a1 >> 0x10) % 100U) < 0x32) {
        FUN_002e3198(arg0, temp_a1);
    } else {
        FUN_002e31f0(arg0, temp_a1);
    }
    FUN_002cc230(arg0, 1);
}