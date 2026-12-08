typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_002d4110();                                   /* extern */

void FUN_002cdb68(void *arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v1;

    if (arg1 != 0) {
        if (((*(s32 *)((char *)arg0 + 0x514)) >= 0x1A5) && ((*(s32 *)((char *)arg0 + 0x510)) < 4)) {
            FUN_002d4110();
        }
    } else {
        temp_v1 = (*(s32 *)((char *)arg0 + 0x554));
        if (temp_v1 == 1) {
            temp_v0 = (*(s32 *)((char *)arg0 + 0x504));
            (*(s32 *)((char *)arg0 + 0x504)) = temp_v1;
            (*(s32 *)((char *)arg0 + 0x508)) = temp_v0;
            (*(s32 *)((char *)arg0 + 0x514)) = 0;
        }
    }
}