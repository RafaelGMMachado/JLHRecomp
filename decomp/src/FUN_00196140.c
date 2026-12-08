struct E { char b[0x18]; };
extern void FUN_00388a48(void *);
extern void FUN_001961a0(void *);

struct E *FUN_00196140(struct E *o)
{
    struct E *p = o;
    int n = 9;
again:
    do { } while (0);
        FUN_00388a48(p);
        n--;
        p++;
    if (n != -1)
        goto again;
    FUN_001961a0(o);
    return o;
}
