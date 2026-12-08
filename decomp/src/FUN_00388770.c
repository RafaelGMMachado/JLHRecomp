/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC180;
extern char D_003D1B50[];
asm(".extern D_003FC180, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388770(void)
{
    int *p = &D_003FC180;
    if (!*p)
        FUN_00345c30(p, D_003D1B50);
    return p;
}
