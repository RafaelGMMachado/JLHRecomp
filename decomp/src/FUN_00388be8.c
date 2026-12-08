/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC190;
extern char D_003D2290[];
asm(".extern D_003FC190, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388be8(void)
{
    int *p = &D_003FC190;
    if (!*p)
        FUN_00345c30(p, D_003D2290);
    return p;
}
