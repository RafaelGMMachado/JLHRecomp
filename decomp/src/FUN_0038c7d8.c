/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC1D8;
extern char D_003D4970[];
asm(".extern D_003FC1D8, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_0038c7d8(void)
{
    int *p = &D_003FC1D8;
    if (!*p)
        FUN_00345c30(p, D_003D4970);
    return p;
}
