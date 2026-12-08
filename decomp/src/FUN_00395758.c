asm(".extern D_003FC220, 4");
extern int D_003FC220;
extern char D_003E3FA8[];
extern void FUN_00345c30(int *, char *);

int *FUN_00395758(void)
{
    int *p = &D_003FC220;
    if (*p == 0) FUN_00345c30(p, D_003E3FA8);
    return p;
}
