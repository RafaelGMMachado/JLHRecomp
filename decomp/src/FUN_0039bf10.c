asm(".extern D_003FC270, 4");
extern int D_003FC270;
extern char D_003E9EF8[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039bf10(void)
{
    int *p = &D_003FC270;
    if (*p == 0) FUN_00345c30(p, D_003E9EF8);
    return p;
}
