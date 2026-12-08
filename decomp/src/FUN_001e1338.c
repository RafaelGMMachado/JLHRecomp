extern int FUN_0025a298(int *);
extern unsigned long FUN_00188fc8(int);
extern void FUN_001df2f0(char *, int);

void FUN_001e1338(char *o)
{
    int *h = (int *)(o + 0x14C);
    if (*h && (FUN_00188fc8(FUN_0025a298(h)) & 0x8000000000UL))
        FUN_001df2f0(o, 0);
}
