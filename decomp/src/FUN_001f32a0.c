extern char D_003B8320[];
extern int D_003F736C;
typedef struct { int x0, x4; char *vt; int xC; int x10; float x14; int x18; } Obj;
extern void FUN_0011b358(Obj *);

Obj *FUN_001f32a0(Obj *o, float f, float g)
{
    FUN_0011b358(o);
    *(char * volatile *)&o->vt = D_003B8320;
    o->xC = (int)(f * 60.0f + (float)D_003F736C);
    o->x10 = -1;
    o->x14 = g;
    o->x18 = 0;
    return o;
}
