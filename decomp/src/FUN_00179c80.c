typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00179e10();                                   /* extern */
s32 FUN_00179e90(s32, s32);                               /* extern */
s8 FUN_00181690(s32);                                 /* extern */
extern s32 D_003FAE54;
extern s32 D_003FAE58;
extern s32 D_003FAE6C;
extern s8 D_003FAEA1;

void FUN_00179c80(void) {
    if (D_003FAE58 == 0) {
        D_003FAE6C = 0;
        D_003FAE54 = 0;
        D_003FAEA1 = FUN_00181690(0);
        FUN_00179e10();
        FUN_00179e90(5, 0);
    }
}