struct O { char p[0xC]; char *vt; };
extern char D_003B69C0[];
extern void FUN_0038d2a8(struct O *);

struct O *FUN_0038d5b8(struct O *o)
{
    FUN_0038d2a8(o);
    o->vt = D_003B69C0;
    return o;
}
