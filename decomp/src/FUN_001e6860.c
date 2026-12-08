extern char D_003B8BC8[];
extern char D_003D9780[];
extern volatile int D_003F736C;
typedef struct { int x0, x4; char *volatile vt; int pad[4]; int x1C; } Obj;
extern void FUN_00380ec0(int, char *, int, int);
extern void FUN_0011b3b8(Obj *, int);
extern void FUN_0017b3b0(Obj *);

void FUN_001e6860(Obj *o, int flags)
{
    o->vt = D_003B8BC8;
    FUN_00380ec0(0x40, D_003D9780, o->x1C, D_003F736C);
    FUN_0011b3b8(o, 0);
    if (flags & 1)
        FUN_0017b3b0(o);
}
