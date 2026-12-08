struct O { int f0; void **f4; char pad[0x14]; int f1c; int f20; };
extern void FUN_0017cd50(struct O *);

static inline int *imax(int *a, int *b)
{
    return *a < *b ? b : a;
}

void *FUN_0017cbf8(struct O *o)
{
    void **p;

    if (!o->f4) {
        FUN_0017cd50(o);
        if (!o->f4)
            return 0;
    }
    p = o->f4;
    o->f4 = *p;
    o->f1c++;
    o->f20 = *imax(&o->f1c, &o->f20);
    return p;
}
