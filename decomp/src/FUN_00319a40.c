typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00147710();                                   /* extern */
s32 FUN_0017b458(s32);                                /* extern */
s32 FUN_001a5540();                                   /* extern */
s32 FUN_001b35b8();                                   /* extern */
s32 FUN_003581e8(s32);                                /* extern */
s32 FUN_00360930();                                   /* extern */
extern s32 D_003F72B4;
extern s32 D_003FBF0C;
extern s32 D_003FBF14;
extern s32 D_003FBF18;

void FUN_00319a40(s32 arg0) {
    if ((D_003FBF0C != 0) || (arg0 != 0)) {
        D_003FBF0C = 0;
        D_003F72B4 = 0xA;
        FUN_00147710();
        if (D_003FBF14 == 0) {

        } else {
            FUN_0017b458(D_003FBF14);
            D_003FBF14 = 0;
        }
        if (D_003FBF18 != 0) {
            FUN_003581e8(D_003FBF18);
            D_003FBF18 = 0;
        }
        FUN_00360930();
        FUN_001a5540();
        FUN_001b35b8();
    }
}