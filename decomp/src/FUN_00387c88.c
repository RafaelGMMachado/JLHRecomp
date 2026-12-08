typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Obj__FUN_00388370 { int a, b, c; void *vt; };
extern char D_003B7E58[];
struct Obj__FUN_00388370 *FUN_00388370(struct Obj__FUN_00388370 *a0, struct Obj__FUN_00388370 *a1);
struct Obj__FUN_00388370 *FUN_00387c88(struct Obj__FUN_00388370 *arg0, struct Obj__FUN_00388370 *arg1) {
    FUN_00388370(arg0, arg1);
    arg0->vt = D_003B7E58;
    (*(s32 *)((char *)arg0 + 0x10)) = (s32) (*(s32 *)((char *)arg1 + 0x10));
    (*(s32 *)((char *)arg0 + 0x14)) = (s32) (*(s32 *)((char *)arg1 + 0x14));
    (*(s32 *)((char *)arg0 + 0x18)) = (s32) (*(s32 *)((char *)arg1 + 0x18));
    (*(s32 *)((char *)arg0 + 0x1C)) = (s32) (*(s32 *)((char *)arg1 + 0x1C));
    (*(s32 *)((char *)arg0 + 0x20)) = (s32) (*(s32 *)((char *)arg1 + 0x20));
    (*(s32 *)((char *)arg0 + 0x24)) = (s32) (*(s32 *)((char *)arg1 + 0x24));
    (*(s32 *)((char *)arg0 + 0x28)) = (s32) (*(s32 *)((char *)arg1 + 0x28));
    (*(s32 *)((char *)arg0 + 0x2C)) = (s32) (*(s32 *)((char *)arg1 + 0x2C));
    return arg0;
}