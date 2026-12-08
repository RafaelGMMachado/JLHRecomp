typedef struct { int x0, x4, x8; char *vt; int x10, x14, x18, x1C, x20, x24, x28, x2C; } Obj;
extern char D_003B7E58[];
extern void FUN_0038d2a8(Obj *);

Obj *FUN_001d6640(Obj *o)
{
    FUN_0038d2a8(o);
    o->x4 = 0;
    o->vt = D_003B7E58;
    o->x8 = 0;
    o->x1C = 0;
    o->x10 = 0;
    o->x28 = 0;
    o->x2C = 0;
    o->x18 = 0;
    return o;
}
