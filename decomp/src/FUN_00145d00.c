/* Clamps D_003F72D0 to 0x80 - a. */
extern int D_003F72D0;
asm(".extern D_003F72D0, 4");

void FUN_00145d00(int a)
{
    int max = 0x80 - a;
    if (D_003F72D0 > max)
        D_003F72D0 = max;
}
