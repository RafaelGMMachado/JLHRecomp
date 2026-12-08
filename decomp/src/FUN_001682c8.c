extern char D_003F7968[8];
extern char D_003F7970[8];
asm(".extern D_003F7968, 8");
asm(".extern D_003F7970, 8");

void FUN_001682c8(int i)
{
    D_003F7970[i] = 1;
    D_003F7968[i] = 0;
}
