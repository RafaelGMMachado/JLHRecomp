/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC100;
extern char D_003CD9F0[];
asm(".extern D_003FC100, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00385fc8(void)
{
    int *p = &D_003FC100;
    if (!*p)
        FUN_00345c30(p, D_003CD9F0);
    return p;
}
