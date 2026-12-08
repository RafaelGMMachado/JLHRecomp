/* Sets a level to 0x80 or 0. */
extern int D_003F78C0;

void FUN_00169c58(int on)
{
    if (!on)
        D_003F78C0 = 0;
    else
        D_003F78C0 = 0x80;
}
