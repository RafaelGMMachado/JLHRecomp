/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC198;
extern char D_003D22A0[];
asm(".extern D_003FC198, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388c28(void)
{
    int *p = &D_003FC198;
    if (!*p)
        FUN_00345c30(p, D_003D22A0);
    return p;
}
