asm(".extern D_003FC240, 4");
extern int D_003FC240;
extern char D_003E5CB0[];
extern void FUN_00345c30(int *, char *);

int *FUN_003984d0(void)
{
    int *p = &D_003FC240;
    if (*p == 0) FUN_00345c30(p, D_003E5CB0);
    return p;
}
