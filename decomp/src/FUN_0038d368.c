struct O { char p[0xC]; char *vt; };
extern char D_003B7DA8[];
extern void FUN_0038d2a8(struct O *);

struct O *FUN_0038d368(struct O *o)
{
    FUN_0038d2a8(o);
    o->vt = D_003B7DA8;
    return o;
}
