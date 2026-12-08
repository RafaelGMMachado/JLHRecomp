extern char D_003B8A58[];
typedef struct { int x0, x4; char *vt; int xC, x10, x14, x18; float x1C; } Obj;
extern void FUN_0011b358(Obj *);

Obj *FUN_001e7230(Obj *o, int a, int b, int c, float f)
{
    FUN_0011b358(o);
    o->vt = D_003B8A58;
    o->xC = a;
    o->x18 = b + c;
    o->x1C = f;
    o->x14 = b;
    o->x10 = 0;
    return o;
}
