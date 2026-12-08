asm(".extern D_003FC208, 4");
extern int D_003FC208;
extern char D_003E2F98[];
extern void FUN_00345c30(int *, char *);

int *FUN_00394648(void)
{
    int *p = &D_003FC208;
    if (*p == 0) FUN_00345c30(p, D_003E2F98);
    return p;
}
