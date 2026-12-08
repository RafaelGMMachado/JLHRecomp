asm(".extern D_003FC1F8, 4");
extern int D_003FC1F8;
extern char D_003DA950[];
extern void FUN_00345c30(int *, char *);

int *FUN_0038e998(void)
{
    int *p = &D_003FC1F8;
    if (*p == 0) FUN_00345c30(p, D_003DA950);
    return p;
}
