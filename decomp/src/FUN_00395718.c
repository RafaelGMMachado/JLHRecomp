asm(".extern D_003FC218, 4");
extern int D_003FC218;
extern char D_003E3F90[];
extern void FUN_00345c30(int *, char *);

int *FUN_00395718(void)
{
    int *p = &D_003FC218;
    if (*p == 0) FUN_00345c30(p, D_003E3F90);
    return p;
}
