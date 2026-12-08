extern char D_003F7D52;
extern char D_003FAE98[4];
extern char D_003FAE9D;
extern int D_003F786C;
extern int D_003F7888;
extern char D_003F7E90;

void FUN_00179e10(void)
{
    if (!D_003F7D52) {
        D_003FAE98[D_003FAE9D] = D_003F786C;
        D_003FAE9D += 1;
        if (!D_003F7888) {
            D_003F7E90 = 1;
            D_003F786C = 1;
        }
    }
}
