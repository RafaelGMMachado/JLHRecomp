/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC128;
extern char D_003CFFD0[];
asm(".extern D_003FC128, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_003869f0(void)
{
    int *p = &D_003FC128;
    if (!*p)
        FUN_00345c30(p, D_003CFFD0);
    return p;
}
