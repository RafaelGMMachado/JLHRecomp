struct O { int x0; int x4; void *vt; };
extern char D_003B7150[];

struct O *FUN_0019dd90(struct O *o, char *a)
{
    o->x4 = (int)(a + 8);
    o->vt = D_003B7150;
    o->x0 = (int)a;
    return o;
}
