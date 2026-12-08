asm(".extern D_003FC250, 4");
extern int D_003FC250;
extern char D_003E9170[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039b2e8(void)
{
    int *p = &D_003FC250;
    if (*p == 0) FUN_00345c30(p, D_003E9170);
    return p;
}
