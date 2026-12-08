struct O { void *vt; };
extern char D_003B7068[];
extern void FUN_0038abc0(struct O *);

struct O *FUN_0019cdf8(struct O *o)
{
    FUN_0038abc0(o);
    o->vt = D_003B7068;
    return o;
}
