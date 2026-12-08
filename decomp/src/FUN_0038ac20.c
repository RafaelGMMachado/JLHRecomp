/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC1A8;
extern char D_003D2E48[];
asm(".extern D_003FC1A8, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_0038ac20(void)
{
    int *p = &D_003FC1A8;
    if (!*p)
        FUN_00345c30(p, D_003D2E48);
    return p;
}
