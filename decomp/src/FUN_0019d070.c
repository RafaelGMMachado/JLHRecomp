struct O { int x0; int x4; void *vt; };
extern char D_003B7050[];

struct O *FUN_0019d070(struct O *o, int a, int b)
{
    o->x0 = a;
    o->vt = D_003B7050;
    o->x4 = b;
    return o;
}
