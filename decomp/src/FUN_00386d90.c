/* Lazy singleton accessor: initialise the object on first use. */
extern int D_003FC138;
extern char D_003D1990[];
asm(".extern D_003FC138, 4");
extern void FUN_00345c30(void *, void *);

int *FUN_00386d90(void)
{
    int *p = &D_003FC138;
    if (!*p)
        FUN_00345c30(p, D_003D1990);
    return p;
}
