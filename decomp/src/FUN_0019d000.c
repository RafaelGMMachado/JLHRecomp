struct O { int x0; int x4; void *vt; };
extern char D_003B7050[];

struct O *FUN_0019d000(struct O *o)
{
    o->vt = D_003B7050;
    o->x4 = 0x7FFFFFFF;
    o->x0 = 0;
    return o;
}
