typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct S__FUN_002e8910 { char pad0[1204]; int a; };
extern unsigned int D_003F7278;
int FUN_002cb710(float a0);
void FUN_002e8910(struct S__FUN_002e8910 *a0);
void FUN_002e8890(struct S__FUN_002e8910 *arg0) {
    u32 temp_a1;

    if (FUN_002cb710(0.5f) != 0) {
        temp_a1 = (D_003F7278 * 0x19660D) + 0x3C6EF35F;
        D_003F7278 = temp_a1;
        if ((s32) ((u32) (temp_a1 >> 0x10) % 100U) < 0x1E) {
            FUN_002e8910(arg0);
        }
    }
}