asm(".extern D_003FC290, 4");
extern int D_003FC290;
extern char D_003ECCD8[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039fbd0(void)
{
    int *p = &D_003FC290;
    if (*p == 0) FUN_00345c30(p, D_003ECCD8);
    return p;
}
