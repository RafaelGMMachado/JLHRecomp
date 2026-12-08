typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003E83B0[]; /* deduzido */
void FUN_002caaf0(void *, int);
void FUN_002cae10(void *, char *);
void FUN_002cb4d0(void *a0);
void FUN_002e7cf0(void *arg0) {
    (*(s32 *)((char *)arg0 + 0x4E4)) = 0;
    (*(s32 *)((char *)arg0 + 0x494)) = 0;
    (*(s32 *)((char *)arg0 + 0x4BC)) = 0;
    (*(s32 *)((char *)arg0 + 0x4B0)) = (s32) (*(s32 *)((char *)arg0 + 0x4AC));
    (*(s32 *)((char *)arg0 + 0x4AC)) = 0xD;
    FUN_002cb4d0(arg0);
    FUN_002caaf0(arg0, -1);
    FUN_002cae10(arg0, D_003E83B0);
}