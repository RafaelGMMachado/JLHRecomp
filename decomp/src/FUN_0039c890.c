asm(".extern D_003FC280, 4");
extern int D_003FC280;
extern char D_003EA5C0[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039c890(void)
{
    int *p = &D_003FC280;
    if (*p == 0) FUN_00345c30(p, D_003EA5C0);
    return p;
}
