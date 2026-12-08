extern int FUN_00179a08(void);
extern int FUN_00148358(void *);
extern char D_003D08B0[];
extern int D_003FAE7C;

void FUN_00179cd0(void)
{
    if (FUN_00179a08() != 8 && FUN_00179a08() != 4 && !FUN_00148358(D_003D08B0))
        D_003FAE7C = 1;
}
