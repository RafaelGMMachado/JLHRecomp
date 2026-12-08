struct O { char p[0xC]; char *vt; };
extern char D_003B7FB8[];
extern void FUN_0038d2a8(struct O *);

struct O *FUN_0038d580(struct O *o)
{
    FUN_0038d2a8(o);
    o->vt = D_003B7FB8;
    return o;
}
