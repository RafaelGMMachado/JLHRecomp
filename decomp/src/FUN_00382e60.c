/* Singleton accessor: constructs the %gp_rel object on first use (gp-extern-first). */
extern int D_003FC0D0;
asm(".extern D_003FC0D0, 4");
extern char D_003CB678[];
extern void FUN_00345c30(void *, char *);

int *FUN_00382e60(void)
{
    int *p = &D_003FC0D0;
    if (!*p)
        FUN_00345c30(p, D_003CB678);
    return p;
}
