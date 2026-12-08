asm(".extern D_003FC248, 4");
extern int D_003FC248;
extern char D_003E9138[];
extern void FUN_00345c30(int *, char *);

int *FUN_0039b1c0(void)
{
    int *p = &D_003FC248;
    if (*p == 0) FUN_00345c30(p, D_003E9138);
    return p;
}
