asm(".extern D_003FC288, 4");
extern int D_003FC288;
extern char D_003EAA58[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039d120(void)
{
    int *p = &D_003FC288;
    if (*p == 0) FUN_00345c30(p, D_003EAA58);
    return p;
}
