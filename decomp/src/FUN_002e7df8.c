typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002caaf0(void *, int);
f32 FUN_002ca258(void *);                           /* extern */
s32 FUN_002cb948(void *);                           /* extern */
s32 FUN_002e77e0(void *);                             /* extern */
extern f32 D_003FBCD0;

void FUN_002e7df8(void *arg0) {
    f32 temp_f20;

    FUN_002caaf0(arg0, 3);
    temp_f20 = FUN_002ca258(arg0);
    if ((*(s32 *)((char *)arg0 + 0x4A0)) != 0) {
        if ((FUN_002cb948(arg0) != 0) && (temp_f20 <= 600.0f)) {
            FUN_002e77e0(arg0);
            (*(s32 *)((char *)arg0 + 0x4A0)) = 0;
        }
    } else if ((FUN_002cb948(arg0) != 0) && (temp_f20 <= D_003FBCD0)) {
        FUN_002e77e0(arg0);
    }
}