extern char D_003B83D8[];
extern int D_003F736C;
typedef struct { int x0, x4; char *vt; int xC; float x10f; } Obj;
extern void FUN_0011b358(Obj *);

Obj *FUN_001f2970(Obj *o, float f, float g)
{
    FUN_0011b358(o);
    *(char * volatile *)&o->vt = D_003B83D8;
    {
        float t = 60.0f;
        f *= t;
        t = (float)D_003F736C;
        o->xC = (int)(f + t);
    }
    o->x10f = g;
    return o;
}
