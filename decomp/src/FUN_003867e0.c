/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC118;
extern char D_003CFF28[];
asm(".extern D_003FC118, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_003867e0(void)
{
    int *p = &D_003FC118;
    if (!*p)
        FUN_00345c30(p, D_003CFF28);
    return p;
}
