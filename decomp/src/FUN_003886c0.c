/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC170;
extern char D_003D1B28[];
asm(".extern D_003FC170, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_003886c0(void)
{
    int *p = &D_003FC170;
    if (!*p)
        FUN_00345c30(p, D_003D1B28);
    return p;
}
