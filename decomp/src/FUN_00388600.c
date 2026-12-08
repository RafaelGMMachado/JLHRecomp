/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC158;
extern char D_003F7D78[];
asm(".extern D_003FC158, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388600(void)
{
    int *p = &D_003FC158;
    if (!*p)
        FUN_00345c30(p, D_003F7D78);
    return p;
}
