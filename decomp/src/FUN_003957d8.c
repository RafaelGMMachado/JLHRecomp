asm(".extern D_003FC230, 4");
extern int D_003FC230;
extern char D_003E4020[];
extern void FUN_00345c30(int *, char *);

int *FUN_003957d8(void)
{
    int *p = &D_003FC230;
    if (*p == 0) FUN_00345c30(p, D_003E4020);
    return p;
}
