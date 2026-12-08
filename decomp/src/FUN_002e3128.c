typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002cb490(void *);                           /* extern */
s32 FUN_002e2a80(void *);                             /* extern */
s32 FUN_002e31e8(void *);                             /* extern */
s32 FUN_002e3350(void *);                             /* extern */

void FUN_002e3128(void *arg0) {
    s32 temp_v1;

    temp_v1 = (*(s32 *)((char *)arg0 + 0x48C));
    switch (temp_v1) {                              /* irregular */
    case 2:
        FUN_002e31e8(arg0);
        break;
    case 3:
        FUN_002e3350(arg0);
        break;
    }
    if (FUN_002cb490(arg0) != 0) {
        FUN_002e2a80(arg0);
    }
}