struct O { char p[0x14C]; int f; };
extern int FUN_0025a298(int *);
int FUN_001e12e8(struct O *o)
{
    int *p = &o->f;
    if (*p)
        return FUN_0025a298(p);
    return 0;
}
