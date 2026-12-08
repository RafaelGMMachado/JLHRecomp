/* Singleton accessor: constructs the %gp_rel object on first use (gp-extern-first). */
extern int D_003FC0C0;
asm(".extern D_003FC0C0, 4");
extern char D_003C9E28[];
extern void FUN_00345c30(void *, char *);

int *FUN_00381170(void)
{
    int *p = &D_003FC0C0;
    if (!*p)
        FUN_00345c30(p, D_003C9E28);
    return p;
}
