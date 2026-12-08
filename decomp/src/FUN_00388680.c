/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC168;
extern char D_003F7D80[];
asm(".extern D_003FC168, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388680(void)
{
    int *p = &D_003FC168;
    if (!*p)
        FUN_00345c30(p, D_003F7D80);
    return p;
}
