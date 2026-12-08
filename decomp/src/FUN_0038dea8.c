struct O { char p[0xC]; char *vt; int a; int b; int c; };
extern char D_003B81D0[];
extern void FUN_0038d2a8(struct O *);

struct O *FUN_0038dea8(struct O *o)
{
    FUN_0038d2a8(o);
    o->a = 0;
    o->vt = D_003B81D0;
    o->b = 0;
    o->c = 0;
    return o;
}
