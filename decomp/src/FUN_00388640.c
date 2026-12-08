/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC160;
extern char D_003D1B18[];
asm(".extern D_003FC160, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388640(void)
{
    int *p = &D_003FC160;
    if (!*p)
        FUN_00345c30(p, D_003D1B18);
    return p;
}
