/* Singleton accessor: constructs the %gp_rel object on first use (gp-extern-first). */
extern int D_003FC0B0;
asm(".extern D_003FC0B0, 4");
extern char D_003C9750[];
extern void FUN_00345c30(void *, char *);

int *FUN_00380dd0(void)
{
    int *p = &D_003FC0B0;
    if (!*p)
        FUN_00345c30(p, D_003C9750);
    return p;
}
