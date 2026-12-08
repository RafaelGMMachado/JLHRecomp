asm(".extern D_003FC1E8, 4");
extern int D_003FC1E8;
extern char D_003D9590[];
extern void FUN_00345c30(int *, char *);

int *FUN_0038e260(void)
{
    int *p = &D_003FC1E8;
    if (*p == 0) FUN_00345c30(p, D_003D9590);
    return p;
}
