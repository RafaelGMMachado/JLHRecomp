/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC1D0;
extern char D_003D4940[];
asm(".extern D_003FC1D0, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_0038c798(void)
{
    int *p = &D_003FC1D0;
    if (!*p)
        FUN_00345c30(p, D_003D4940);
    return p;
}
