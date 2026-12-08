typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003E83B0[]; /* deduzido */
void FUN_002cae10(void *, char *);
void FUN_002e79a0(void *arg0) {
    s32 temp_a0;

    temp_a0 = (*(s32 *)((char *)arg0 + 0x4AC));
    (*(s32 *)((char *)arg0 + 0x4AC)) = 3;
    (*(s32 *)((char *)arg0 + 0x4B0)) = temp_a0;
    (*(s32 *)((char *)arg0 + 0x490)) = 1;
    (*(s32 *)((char *)arg0 + 0x4BC)) = 0;
    (*(s32 *)((char *)arg0 + 0x494)) = 0;
    FUN_002cae10(arg0, D_003E83B0);
}