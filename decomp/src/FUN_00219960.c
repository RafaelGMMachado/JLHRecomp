/* Hypothesis: calls only when the small-data global is zero. */
asm(".extern D_003F8C3C, 4");
extern int D_003F8C3C;
extern int FUN_0019e5a8(void);

int FUN_00219960(void)
{
    if (D_003F8C3C)
        return 0;
    return FUN_0019e5a8();
}
