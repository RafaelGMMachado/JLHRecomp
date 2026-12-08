extern void FUN_001c9ed0(char *, int, int, int);
extern void FUN_00274768(char *);

int FUN_001f4d80(char *o, int a, int b, int c, int d)
{
    int r;
    FUN_001c9ed0(o, a, c, d);
    r = 0;
    if (*(int *)(o + 0x1B4))
        r = *(int *)(*(int *)(o + 0x1B4) + 0xC);
    if (b && r)
        FUN_00274768(o);
    return r;
}
