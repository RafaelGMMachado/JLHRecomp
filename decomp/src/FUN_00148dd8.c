/* Passes D_003F738D == 1 to FUN_001a5a10. */
extern char D_003F738D;
asm(".extern D_003F738D, 1");
extern void FUN_001a5a10(int);

void FUN_00148dd8(void)
{
    FUN_001a5a10(D_003F738D == 1);
}
