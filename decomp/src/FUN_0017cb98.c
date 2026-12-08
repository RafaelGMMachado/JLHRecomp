struct O { int a, b; int f8; unsigned int fc; };
extern void FUN_0017cc90(struct O *);

static inline unsigned int *umax(unsigned int *a, unsigned int *b)
{
    return *b < *a ? a : b;
}

void FUN_0017cb98(struct O *o, unsigned int n, int c)
{
    unsigned int v, lo, t;

    FUN_0017cc90(o);
    v = n;
    lo = 4;
    t = *umax(&v, &lo);
    o->f8 = c;
    o->fc = t;
}
