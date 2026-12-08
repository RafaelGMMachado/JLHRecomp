/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC188;
extern char D_003D1B60[];
asm(".extern D_003FC188, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_003887b0(void)
{
    int *p = &D_003FC188;
    if (!*p)
        FUN_00345c30(p, D_003D1B60);
    return p;
}
