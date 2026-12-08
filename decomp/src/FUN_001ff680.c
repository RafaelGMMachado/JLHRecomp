extern char D_003B9088[];
extern char D_003DB2D0[];
extern char D_003DB2E0[];
extern char D_003DB2F8[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_001ff680(Obj *o)
{
    FUN_0019e3d8(o, 6, 0, D_003DB2D0, D_003DB2E0, D_003DB2F8);
    o->vt = D_003B9088;
    o->x368 = 0;
    o->x36C = 1;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
