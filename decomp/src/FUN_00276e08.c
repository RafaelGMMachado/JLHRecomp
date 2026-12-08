extern int FUN_00277ba8(void);

int FUN_00276e08(void)
{
    int r = FUN_00277ba8();
    int x;
    if (r == 1)
        return 4;
    x = 0;
    if (r == 2)
        x = 10;
    return x;
}
