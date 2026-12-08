typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002a8330(void *, int);
void FUN_002a8308(void *arg0, u32 arg1) {
    if (arg1 < 3U) {
        FUN_002a8330(arg0, (s32) arg1);
    }
}