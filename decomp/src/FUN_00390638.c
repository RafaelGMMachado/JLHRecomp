asm(".extern D_003FC200, 4");
extern int D_003FC200;
extern char D_003DCDD8[];
extern void FUN_00345c30(int *, char *);

int *FUN_00390638(void)
{
    int *p = &D_003FC200;
    if (*p == 0) FUN_00345c30(p, D_003DCDD8);
    return p;
}
