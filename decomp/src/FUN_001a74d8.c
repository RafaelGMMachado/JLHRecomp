struct VEnt { short delta; short index; int (*fn)(void *, int); };
struct G { struct VEnt *vt; };
struct Out { int a; int b; };
extern struct G *D_003F81D0;
extern void FUN_001aa2a0(void);
extern void FUN_001a7560(struct Out *o, int v);

struct Out *FUN_001a74d8(struct Out *o, int key)
{
    int r;
    if (D_003F81D0 == 0)
        FUN_001aa2a0();
    r = D_003F81D0->vt[1].fn((char *)D_003F81D0 + D_003F81D0->vt[1].delta, key);
    if (r != 0) {
        FUN_001a7560(o, r);
    } else {
        o->a = key;
        o->b = 0;
    }
    return o;
}
