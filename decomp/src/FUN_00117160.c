asm(".extern D_003F6ED0, 4");
asm(".extern D_003F6ED8, 4");
asm(".extern D_003F6F04, 4");
extern int D_003F6ED0;
extern int D_003F6ED8;
extern int D_003F6F04;
extern int D_003FA97C;
extern int D_003F7370;

void FUN_00117160(int a, int b)
{
    D_003F6ED0 = a;
    D_003F6ED8 = D_003F7370;
    D_003FA97C = b;
    if (b)
        D_003F6F04 = 0;
}
