/* if-else-order: the game tests "on" with bnez and the fall-through block
   stores 0, so the source puts the !on branch first. */
extern int D_003F78C0;

void FUN_00169c58(int on)
{
    if (!on)
        D_003F78C0 = 0;
    else
        D_003F78C0 = 0x80;
}
