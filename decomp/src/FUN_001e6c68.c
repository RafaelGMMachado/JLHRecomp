/* Hypothesis: virtual call on o->f3C->f830. */
struct VEnt { short delta; short index; int (*fn)(); };
struct B { char p[0x30]; struct VEnt *vt; };
struct M { char p[0x830]; struct B *f830; };
struct O { char p[0x3C]; struct M *f3C; };

int FUN_001e6c68(struct O *o)
{
    struct B *b = o->f3C->f830;
    if (b->vt)
        return b->vt[2].fn((char *)b + b->vt[2].delta);
    else
        return b->vt[2].fn((char *)b + b->vt[2].delta);
}
