asm(".extern D_003F8050, 4");
asm(".extern D_003F8054, 1");
asm(".extern D_003F8055, 1");
extern int D_003F8050;
extern char D_003F8054;
extern char D_003F8055;
extern int D_003FABF4;
extern void FUN_00169c58(int);

int FUN_001a5fb0(void)
{
    int r;
    if (D_003FABF4) {
        D_003F8054 = 0;
        D_003F8050 = 1;
        D_003F8055 = 0;
        FUN_00169c58(0);
        r = 1;
    } else {
        D_003F8050 = 0;
        r = 0;
    }
    return r;
}
