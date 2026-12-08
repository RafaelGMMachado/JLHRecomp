asm(".extern D_003FC228, 4");
extern int D_003FC228;
extern char D_003E3FF8[];
extern void FUN_00345c30(int *, char *);

int *FUN_00395798(void)
{
    int *p = &D_003FC228;
    if (*p == 0) FUN_00345c30(p, D_003E3FF8);
    return p;
}
