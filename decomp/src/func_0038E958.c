asm(".extern D_003FC1F0, 4");
extern int D_003FC1F0;
extern char D_003DA938[];
extern void FUN_00345c30(int *, char *);

int *func_0038E958(void)
{
    int *p = &D_003FC1F0;
    if (*p == 0) FUN_00345c30(p, D_003DA938);
    return p;
}
