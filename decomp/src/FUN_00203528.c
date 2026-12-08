extern char D_003B9250[];
extern char D_003DB830[];
extern char D_003DB840[];
extern char D_003DB858[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void FUN_0019e3d8(Obj *, int, int, char *, char *, char *);

Obj *FUN_00203528(Obj *o)
{
    FUN_0019e3d8(o, 7, 0, D_003DB830, D_003DB840, D_003DB858);
    o->vt = D_003B9250;
    o->x368 = 0;
    o->x36C = 1;
    o->x360 = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
