struct F { float v; };
struct O { char p[0x10]; struct F *f; };
struct R { char p[0xC]; float v; char q[0xC]; int z; };

struct R *FUN_0033b488(struct O *o, struct R *r)
{
    struct F *f;
    if (o) {
        f = o->f;
        if (f)
            goto ok;
    }
    return 0;
ok:
    r->v = f->v;
    r->z = 0;
    return r;
}
