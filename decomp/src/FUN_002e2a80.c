typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct S__FUN_002e2d68 { char pad0[1164]; int a; };
struct S__FUN_002e3008 { char pad0[1160]; int a; char pad1[4]; int b; };
void FUN_002ca790(void *, int, int);
void FUN_002cad58(void *a0);
void FUN_002cc230(void *, int);
int FUN_002cc2a0(void *);
void FUN_002e2d68(struct S__FUN_002e2d68 *a0);
void FUN_002e3008(struct S__FUN_002e3008 *a0);
void FUN_002e2a80(struct S__FUN_002e3008 *arg0) {
    FUN_002cc230(arg0, 0);
    if (FUN_002cc2a0(arg0) != 0) {
        FUN_002e3008(arg0);
        return;
    }
    arg0->b = 0;
    arg0->a = 1;
    FUN_002cad58(arg0);
    FUN_002e2d68((struct S__FUN_002e2d68 *) arg0);
    (*(s32 *)((char *)arg0 + 0x49C)) = 0;
    FUN_002ca790(arg0, 3, 1);
}