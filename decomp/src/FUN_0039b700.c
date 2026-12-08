asm(".extern D_003FC258, 4");
extern int D_003FC258;
extern char D_003E9928[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039b700(void)
{
    int *p = &D_003FC258;
    if (*p == 0) FUN_00345c30(p, D_003E9928);
    return p;
}
