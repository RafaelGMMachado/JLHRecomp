/* Hypothesis: calls only when the global is zero. */
extern int D_003F8B48;
extern int FUN_0019e5a8(void);

int FUN_00207d00(void)
{
    if (D_003F8B48)
        return 0;
    return FUN_0019e5a8();
}
