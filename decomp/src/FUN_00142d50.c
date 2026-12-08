/* Forwards the angle shifted by a quarter turn (0x4000 of 0x10000). */
extern int FUN_00142c98(int);

int FUN_00142d50(int a)
{
    return FUN_00142c98(a - 0x4000);
}
