/* Lazily creates the singleton. */
extern void *D_003F79B0;
extern void *FUN_0017c778(int);
extern void *FUN_0016a160(void *);
asm(".extern D_003F79B0, 4");

void *FUN_0016a1b0(void)
{
    if (D_003F79B0 == 0)
        D_003F79B0 = FUN_0016a160(FUN_0017c778(0x7C));
    return D_003F79B0;
}
