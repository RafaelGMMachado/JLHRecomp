asm(".extern D_003F7EE0, 4");
extern int D_003F7EE0;
extern int FUN_00196a78(int);
extern void FUN_0017c7e8(int);

void FUN_00196cc0(void)
{
    if (D_003F7EE0) {
        if (FUN_00196a78(D_003F7EE0) == -1) {
            FUN_0017c7e8(D_003F7EE0);
            D_003F7EE0 = 0;
        }
    }
}
