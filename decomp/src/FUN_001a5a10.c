asm(".extern D_003F7F9C, 4");
extern int D_003F7F98;
extern int D_003F7F9C;

void FUN_001a5a10(int a)
{
    D_003F7F98 = a;
    if (a)
        D_003F7F9C = 0x1FFBFF;
}
