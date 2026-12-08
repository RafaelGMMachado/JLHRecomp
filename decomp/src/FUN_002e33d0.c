typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003E8100[]; /* deduzido */
void FUN_002cac98(void *a0);
void FUN_002cae10(void *, char *);
void FUN_002e5860(void *);
void FUN_002e33d0(void *arg0) {
    FUN_002e5860(arg0);
    (*(s32 *)((char *)arg0 + 0x490)) = 0;
    (*(s32 *)((char *)arg0 + 0x488)) = 4;
    FUN_002cac98(arg0);
    FUN_002cae10(arg0, D_003E8100);
}