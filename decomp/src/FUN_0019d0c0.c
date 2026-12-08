typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00380ef8(void *);                           /* extern */

void *FUN_0019d0c0(void *arg0, void *arg1) {
    (*(s32 *)((char *)arg0 + 0x0)) = FUN_00380ef8(arg1);
    (*(s32 *)((char *)arg0 + 0x4)) = (s32) (*(s32 *)((char *)arg1 + 0x4));
    return arg0;
}