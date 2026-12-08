typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00188fc8(s32);                              /* extern */
s32 FUN_0025a200(s32 *, s32);                           /* extern */
s32 FUN_0025a298(s32 *);                            /* extern */
extern s32 D_003FB480;

s32 FUN_0022fa90(void) {
    if (D_003FB480 != 0) {
        if (FUN_00188fc8(FUN_0025a298(&D_003FB480)) & 0x800000) {
            FUN_0025a200(&D_003FB480, 0);
        }
    }
    return D_003FB480 == 0;
}