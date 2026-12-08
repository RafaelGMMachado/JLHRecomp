/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC1C0;
extern char D_003D48C8[];
asm(".extern D_003FC1C0, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_0038c610(void)
{
    int *p = &D_003FC1C0;
    if (!*p)
        FUN_00345c30(p, D_003D48C8);
    return p;
}
