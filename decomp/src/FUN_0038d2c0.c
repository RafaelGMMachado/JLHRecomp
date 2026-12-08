struct O { char p[0xC]; char *vt; };
extern char D_003B7DE0[];
extern void FUN_0038d2a8(struct O *);

struct O *FUN_0038d2c0(struct O *o)
{
    FUN_0038d2a8(o);
    o->vt = D_003B7DE0;
    return o;
}
