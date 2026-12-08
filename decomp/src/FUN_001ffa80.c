extern char D_003B9120[];
extern char D_003F8B00[];
extern char D_003DB560[];
extern char D_003DB578[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_001ffa80(Obj *o)
{
    FUN_0019e3d8(o, 5, 0, D_003F8B00, D_003DB560, D_003DB578);
    o->vt = D_003B9120;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
