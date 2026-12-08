/* Sets several state flags.  The cc1 scheduler reorders the independent
   stores; this source order gives the game's store order. */
extern int D_003FAC4C;
extern char D_003F78BF;
extern int D_003F786C;
extern char D_003F7E90;

void FUN_0015f4a8(int a)
{
    D_003F786C = 1;
    D_003F7E90 = 1;
    D_003FAC4C = 1;
    D_003F78BF = a ^ 1;
}
