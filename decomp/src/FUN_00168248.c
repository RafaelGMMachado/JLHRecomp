extern unsigned char D_003F7970[8];
extern char D_003F7968[8];
asm(".extern D_003F7970, 8");
asm(".extern D_003F7968, 8");

void FUN_00168248(int i)
{
    if (D_003F7970[i] == 1) {
        if (D_003F7968[i] >= 0) {
            D_003F7968[i] += 0x10;
            if ((unsigned char)D_003F7968[i] == 0x80)
                D_003F7970[i] = 0;
        }
    } else if (D_003F7970[i] == 2) {
        if ((unsigned char)D_003F7968[i] != 0) {
            D_003F7968[i] -= 0x10;
            if ((unsigned char)D_003F7968[i] == 0)
                D_003F7970[i] = 0;
        }
    }
}
