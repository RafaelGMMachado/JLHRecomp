typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002cb490(void *);                           /* extern */
s32 FUN_00313a08(void *);                             /* extern */
s32 FUN_00315a78();                                   /* extern */

void FUN_00315a20(void *arg0) {
    if ((*(s32 *)((char *)arg0 + 0x4B4)) == 4) {
        FUN_00315a78();
        return;
    }
    if (FUN_002cb490(arg0) != 0) {
        FUN_00313a08(arg0);
    }
}