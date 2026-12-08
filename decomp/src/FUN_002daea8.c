typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002da5e8();                                   /* extern */
extern s32 D_003FBC3C;

void FUN_002daea8(void *arg0) {
    if ((*(s32 *)((char *)arg0 + 0x490)) == 0x25) {
        (*(s32 *)((char *)arg0 + 0x498)) = 1;
    }
    if ((*(s32 *)((char *)arg0 + 0x490)) == 0x50) {
        (*(s32 *)((char *)arg0 + 0x498)) = 0;
    }
    if ((*(s32 *)((char *)arg0 + 0x490)) >= D_003FBC3C) {
        FUN_002da5e8();
    }
}