/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC178;
extern char D_003D1B38[];
asm(".extern D_003FC178, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388700(void)
{
    int *p = &D_003FC178;
    if (!*p)
        FUN_00345c30(p, D_003D1B38);
    return p;
}
