/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC110;
extern char D_003CDA38[];
asm(".extern D_003FC110, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00386048(void)
{
    int *p = &D_003FC110;
    if (!*p)
        FUN_00345c30(p, D_003CDA38);
    return p;
}
