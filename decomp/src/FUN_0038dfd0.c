asm(".extern D_003FC1E0, 4");
extern int D_003FC1E0;
extern char D_003D8948[];
extern void FUN_00345c30(int *, char *);

int *FUN_0038dfd0(void)
{
    int *p = &D_003FC1E0;
    if (*p == 0) FUN_00345c30(p, D_003D8948);
    return p;
}
