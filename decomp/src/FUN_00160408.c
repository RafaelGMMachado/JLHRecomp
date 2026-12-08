/* Calls FUN_0015f950 while D_003F7870 is clear. */
extern int D_003F7870;
extern void FUN_0015f950(void);

void FUN_00160408(void)
{
    if (D_003F7870 == 0)
        FUN_0015f950();
}
