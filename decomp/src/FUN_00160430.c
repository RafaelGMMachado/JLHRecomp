extern int D_003F7870;
extern int D_003F7368;
extern char D_003F6F38;
extern void FUN_001bc0a0(void);
extern void FUN_00160400(void);
extern void FUN_001bb878(int);
extern void FUN_00162c70(void);
extern void FUN_00166b60(void);

void FUN_00160430(void)
{
    if (!D_003F7870) {
        FUN_001bc0a0();
        FUN_00160400();
        FUN_001bb878(D_003F7368);
        if (!D_003F6F38)
            FUN_00162c70();
        FUN_00166b60();
    }
}
