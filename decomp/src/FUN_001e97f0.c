/* Hypothesis: virtual call on FUN_0025a298(this+4)->f830. */
struct VEnt { short delta; short index; int (*fn)(); };
struct B { char p[0x30]; struct VEnt *vt; };
struct M { char p[0x830]; struct B *f830; };
extern struct M *FUN_0025a298(void *);

int FUN_001e97f0(char *o)
{
    struct B *b = FUN_0025a298(o + 4)->f830;
    if (b->vt)
        return b->vt[2].fn((char *)b + b->vt[2].delta);
    else
        return b->vt[2].fn((char *)b + b->vt[2].delta);
}
