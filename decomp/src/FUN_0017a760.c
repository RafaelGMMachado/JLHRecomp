extern int D_003FAED0;
extern int FUN_0034d778(int, int, int);
extern int FUN_0017b218(void);

int FUN_0017a760(void)
{
    if (D_003FAED0 == 1)
        return 1;
    if (FUN_0034d778(1, 0, 0) != -1)
        return 1;
    if (FUN_0017b218())
        return 0;
    return 1;
}
