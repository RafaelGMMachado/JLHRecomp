/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC1B8;
extern char D_003F7F70[];
asm(".extern D_003FC1B8, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_0038acb0(void)
{
    int *p = &D_003FC1B8;
    if (!*p)
        FUN_00345c30(p, D_003F7F70);
    return p;
}
