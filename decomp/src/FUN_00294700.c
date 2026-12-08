/* Lazy singleton: allocate and construct on first use. */
asm(".extern D_003F9850, 4");
extern void *D_003F9850;
extern void *FUN_0017c778(int);
extern void *FUN_00294680(void *);

void *FUN_00294700(void)
{
    if (!D_003F9850)
        D_003F9850 = FUN_00294680(FUN_0017c778(0xEC));
    return D_003F9850;
}
