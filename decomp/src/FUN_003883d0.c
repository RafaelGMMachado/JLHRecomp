/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC148;
extern char D_003D1AE8[];
asm(".extern D_003FC148, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_003883d0(void)
{
    int *p = &D_003FC148;
    if (!*p)
        FUN_00345c30(p, D_003D1AE8);
    return p;
}
