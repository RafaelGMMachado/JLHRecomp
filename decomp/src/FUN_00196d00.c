asm(".extern D_003F7EE0, 4");
extern int D_003F7EE0;
extern void FUN_0017c7e8(int);

void FUN_00196d00(void)
{
    if (D_003F7EE0) {
        FUN_0017c7e8(D_003F7EE0);
        D_003F7EE0 = 0;
    }
}
