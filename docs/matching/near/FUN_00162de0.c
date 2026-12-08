extern char D_003F7D52;
extern int D_003F786C;
extern int D_003F6ECC;
extern char D_003F798C;

int FUN_00162de0(void)
{
    int r = D_003F786C;
    if (D_003F7D52 == 0) {
        int v = 0;
        if (r != 0 || D_003F6ECC != 0 || D_003F798C != 0)
            v = 1;
        r = v;
    }
    return r;
}
