struct A { char p[0x10]; float *f; };
struct B { char p[0x94]; struct A *a; };
struct O { char p[0x30]; struct B *b; };
struct R { char p[0xC]; float v; char q[0xC]; int z; };

void FUN_0033d030(struct O *o, struct R *r)
{
    struct A *a = o->b->a;
    if (a) {
        float *p = a->f;
        if (p) {
            float x = *p;
            r->z = 0;
            r->v = x;
        }
    }
}
