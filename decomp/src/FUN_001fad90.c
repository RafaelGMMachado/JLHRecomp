extern char D_003B8F50[];
extern char D_003F8AB8[];
extern char D_003DAB30[];
extern char D_003DAB48[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_001fad90(Obj *o)
{
    FUN_0019e3d8(o, 8, 0, D_003F8AB8, D_003DAB30, D_003DAB48);
    o->vt = D_003B8F50;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
