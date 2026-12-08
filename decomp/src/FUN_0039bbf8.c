asm(".extern D_003FC260, 4");
extern int D_003FC260;
extern char D_003E9C20[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039bbf8(void)
{
    int *p = &D_003FC260;
    if (*p == 0) FUN_00345c30(p, D_003E9C20);
    return p;
}
