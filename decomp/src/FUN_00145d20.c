/* Stores three values biased by 0x80. */
extern int D_003F72D4;
extern int D_003F72D8;
extern int D_003F72DC;
asm(".extern D_003F72D4, 4");
asm(".extern D_003F72D8, 4");
asm(".extern D_003F72DC, 4");

void FUN_00145d20(int a, int b, int c)
{
    D_003F72D4 = a + 0x80;
    D_003F72D8 = b + 0x80;
    D_003F72DC = c + 0x80;
}
