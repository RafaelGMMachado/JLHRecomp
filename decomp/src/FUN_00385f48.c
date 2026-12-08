/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC0F0;
extern char D_003CD9B0[];
asm(".extern D_003FC0F0, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00385f48(void)
{
    int *p = &D_003FC0F0;
    if (!*p)
        FUN_00345c30(p, D_003CD9B0);
    return p;
}
