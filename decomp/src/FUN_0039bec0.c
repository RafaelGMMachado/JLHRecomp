asm(".extern D_003FC268, 4");
extern int D_003FC268;
extern char D_003E9C58[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039bec0(void)
{
    int *p = &D_003FC268;
    if (*p == 0) FUN_00345c30(p, D_003E9C58);
    return p;
}
