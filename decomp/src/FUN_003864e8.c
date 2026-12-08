/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC0E8;
extern char D_003CDA78[];
asm(".extern D_003FC0E8, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_003864e8(void)
{
    int *p = &D_003FC0E8;
    if (!*p)
        FUN_00345c30(p, D_003CDA78);
    return p;
}
