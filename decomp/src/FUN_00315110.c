typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002cb490();                                 /* extern */
s32 FUN_002cb4b0(void *);                           /* extern */
s32 FUN_00313a08(void *);                             /* extern */

void FUN_00315110(void *arg0) {
    if ((FUN_002cb490() != 0) || (FUN_002cb4b0(arg0) != 0)) {
        (*(s32 *)((char *)arg0 + 0x48C)) = 0;
        FUN_00313a08(arg0);
    }
}