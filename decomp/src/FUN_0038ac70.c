/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC1B0;
extern char D_003F7F68[];
asm(".extern D_003FC1B0, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_0038ac70(void)
{
    int *p = &D_003FC1B0;
    if (!*p)
        FUN_00345c30(p, D_003F7F68);
    return p;
}
