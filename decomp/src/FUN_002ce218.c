typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002cdbd0(void *, s32, void *);                  /* extern */

void FUN_002ce218(void *arg0, s32 arg1) {
    (*(s32 *)((char *)arg0 + 0x51C)) = arg1;
    (*(s32 *)((char *)arg0 + 0x508)) = (s32) (*(s32 *)((char *)arg0 + 0x504));
    (*(s32 *)((char *)arg0 + 0x504)) = 3;
    (*(s32 *)((char *)arg0 + 0x514)) = 0;
    if ((*(s32 *)((char *)arg0 + 0x554)) == 0) {
        FUN_002cdbd0(arg0, 1, arg0);
    }
}