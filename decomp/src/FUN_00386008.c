/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC108;
extern char D_003CDA08[];
asm(".extern D_003FC108, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00386008(void)
{
    int *p = &D_003FC108;
    if (!*p)
        FUN_00345c30(p, D_003CDA08);
    return p;
}
