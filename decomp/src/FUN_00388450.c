/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC140;
extern char D_003D1B08[];
asm(".extern D_003FC140, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00388450(void)
{
    int *p = &D_003FC140;
    if (!*p)
        FUN_00345c30(p, D_003D1B08);
    return p;
}
