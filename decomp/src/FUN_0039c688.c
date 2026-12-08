asm(".extern D_003FC278, 4");
extern int D_003FC278;
extern char D_003EA588[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039c688(void)
{
    int *p = &D_003FC278;
    if (*p == 0) FUN_00345c30(p, D_003EA588);
    return p;
}
