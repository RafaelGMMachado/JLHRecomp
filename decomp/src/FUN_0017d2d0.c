struct O { char pad[0x44]; void *vt; int f48, f4c, f50, f54; };
extern char D_003B6700[];
extern void FUN_0017ca68(struct O *);

struct O *FUN_0017d2d0(struct O *o)
{
    FUN_0017ca68(o);
    o->f48 = 0;
    o->vt = D_003B6700;
    o->f4c = 0;
    o->f50 = 0;
    o->f54 = 0;
    return o;
}
