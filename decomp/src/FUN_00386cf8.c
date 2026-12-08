/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC130;
extern char D_003D0180[];
asm(".extern D_003FC130, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00386cf8(void)
{
    int *p = &D_003FC130;
    if (!*p)
        FUN_00345c30(p, D_003D0180);
    return p;
}
