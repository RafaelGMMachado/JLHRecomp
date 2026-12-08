extern char D_003F78BF;
extern short D_003F7982;
extern int D_003F6ECC;
extern int FUN_0019a250(void);
asm(".extern D_003F78BF, 1");
asm(".extern D_003F7982, 2");

void FUN_00167fb0(void)
{
    if (D_003F78BF == 0 && FUN_0019a250() == 0 && D_003F6ECC == 0 && D_003F7982 > 0)
        D_003F7982--;
}
