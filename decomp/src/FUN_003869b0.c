/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC120;
extern char D_003CFFA8[];
asm(".extern D_003FC120, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_003869b0(void)
{
    int *p = &D_003FC120;
    if (!*p)
        FUN_00345c30(p, D_003CFFA8);
    return p;
}
