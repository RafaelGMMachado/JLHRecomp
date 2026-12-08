extern void FUN_00381290(void *);

char *FUN_003811b0(char *o)
{
    int *p;
    FUN_00381290(o);
    FUN_00381290(o + 0x10);
    p = (int *)(o + 0x20);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    return o;
}
