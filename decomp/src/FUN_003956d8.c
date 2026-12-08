asm(".extern D_003FC210, 4");
extern int D_003FC210;
extern char D_003F9778[];
extern void FUN_00345c30(int *, char *);

int *FUN_003956d8(void)
{
    int *p = &D_003FC210;
    if (*p == 0) FUN_00345c30(p, D_003F9778);
    return p;
}
