/* Clears state flags unless D_003F6DF8 is set. */
extern int D_003F6DF8;
extern int D_003FAC4C;
extern int D_003F786C;
extern char D_003F7E90;
extern void FUN_0015f3a0(int);

void FUN_0015f4d0(int a)
{
    if (D_003F6DF8 == 0) {
        D_003FAC4C = 0;
        D_003F786C = 0;
        D_003F7E90 = 0;
        if (a >= 0)
            FUN_0015f3a0(a);
    }
}
