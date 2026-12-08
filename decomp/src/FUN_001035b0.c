extern void *D_006C2DCC[];
extern int D_003F85F8;
extern int D_003F85FC;
extern int FUN_00188fc8(void *);
int FUN_001035b0(void)
{
    if ((!D_006C2DCC[0] || (FUN_00188fc8(D_006C2DCC[0]) & 0x800000)) && D_003F85F8 == 2) {
        D_003F85FC = 1;
    } else {
        D_003F85FC = 0;
    }
    return D_003F85FC;
}
