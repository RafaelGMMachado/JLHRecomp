/* Singleton accessor: constructs the %gp_rel object on first use (gp-extern-first). */
extern int D_003FC0C8;
asm(".extern D_003FC0C8, 4");
extern char D_003F7270[];
extern void FUN_00345c30(void *, char *);

int *FUN_00381d38(void)
{
    int *p = &D_003FC0C8;
    if (!*p)
        FUN_00345c30(p, D_003F7270);
    return p;
}
