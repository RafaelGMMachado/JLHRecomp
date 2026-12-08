/* Contrast for if-else-order: the same function with the condition written
   the natural way.  cc1 lays out the "then" block right after the branch, so
   the branch sense and the two delay-slot stores swap places: 3 words differ. */
extern int D_003F78C0;

void FUN_00169c58(int on)
{
    if (on)
        D_003F78C0 = 0x80;
    else
        D_003F78C0 = 0;
}
