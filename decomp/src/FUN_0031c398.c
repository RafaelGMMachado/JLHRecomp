typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0031c358();                                 /* extern */
extern s32 D_003FBF50;

s32 FUN_0031c398(void) {
    s32 var_a1;

    var_a1 = FUN_0031c358();
    if (D_003FBF50 == 0x07EFFC00) {
        var_a1 += 0xFA100400;
    }
    return var_a1;
}