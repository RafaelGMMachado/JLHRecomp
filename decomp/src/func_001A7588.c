typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0038b050(void *);                             /* extern */

void func_001A7588(void *arg0, s32 arg1) {
    (*(s32 *)((char *)arg0 + 0xF0C)) = arg1;
    if (arg1 == 0) {
        FUN_0038b050(arg0 + 0x7C);
    }
}