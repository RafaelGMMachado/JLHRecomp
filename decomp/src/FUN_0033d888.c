typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0032a7a8(s32);                                  /* extern */
s32 FUN_0033d508(void *, s32, s32);                       /* extern */
extern s32 D_003FA114;

void FUN_0033d888(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if ((*(s32 *)((char *)arg0 + 0x58)) != 0) {
        if (D_003FA114 == 0) {
            FUN_0032a7a8(arg1);
        }
        FUN_0033d508(arg0, arg2, arg3);
    }
}