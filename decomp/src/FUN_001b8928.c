asm(".extern D_003F8544, 4");
asm(".extern D_003F853C, 4");
extern int D_003F8544;
extern int D_003F853C;
extern char D_003D5CA0[];
extern void FUN_0017b458(int);
extern int FUN_0017b478(int, char *);
extern void FUN_001b8720(void);

void FUN_001b8928(int n)
{
    if (D_003F8544) {
        FUN_0017b458(D_003F8544);
        D_003F8544 = 0;
        D_003F853C = 0;
    }
    if (n) {
        D_003F8544 = FUN_0017b478(n * 0x12B0, D_003D5CA0);
        D_003F853C = n;
        FUN_001b8720();
    }
}
