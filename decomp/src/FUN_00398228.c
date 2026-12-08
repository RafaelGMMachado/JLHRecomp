asm(".extern D_003FC238, 4");
extern int D_003FC238;
extern char D_003E5BF8[];
extern void FUN_00345c30(int *, char *);

int *FUN_00398228(void)
{
    int *p = &D_003FC238;
    if (*p == 0) FUN_00345c30(p, D_003E5BF8);
    return p;
}
