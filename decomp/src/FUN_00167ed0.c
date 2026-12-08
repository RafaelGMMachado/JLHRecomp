extern unsigned char D_003F7968[8];
asm(".extern D_003F7968, 8");

int FUN_00167ed0(unsigned int i)
{
    if (i >= 2)
        return 0;
    return D_003F7968[i] != 0;
}
