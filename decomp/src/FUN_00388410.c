/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC150;
extern char D_003D1AF8[];
asm(".extern D_003FC150, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388410(void)
{
    int *p = &D_003FC150;
    if (!*p)
        FUN_00345c30(p, D_003D1AF8);
    return p;
}
