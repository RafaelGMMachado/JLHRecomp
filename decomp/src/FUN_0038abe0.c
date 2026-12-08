/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC1A0;
extern char D_003D2B30[];
asm(".extern D_003FC1A0, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_0038abe0(void)
{
    int *p = &D_003FC1A0;
    if (!*p)
        FUN_00345c30(p, D_003D2B30);
    return p;
}
