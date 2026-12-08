typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002caaf0(void *, int);
int FUN_002cc2a0(void *);
s32 FUN_00313a08(void *);                             /* extern */

void FUN_00313d88(void *arg0) {
    FUN_002caaf0(arg0, 3);
    if (FUN_002cc2a0(arg0) == 0) {
        (*(s32 *)((char *)arg0 + 0x490)) = 0;
        FUN_00313a08(arg0);
    }
}