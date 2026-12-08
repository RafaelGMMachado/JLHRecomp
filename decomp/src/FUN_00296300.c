/* Lazy singleton: allocate and construct on first use. */
asm(".extern D_003F9854, 4");
extern void *D_003F9854;
extern void *FUN_0017b380(int);
extern void *FUN_002960e8(void *);

void *FUN_00296300(void)
{
    if (!D_003F9854)
        D_003F9854 = FUN_002960e8(FUN_0017b380(0x318));
    return D_003F9854;
}
