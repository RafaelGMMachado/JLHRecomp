/* Runs the setup once the flag is clear. */
extern int D_003F786C;
extern void *FUN_00171ea0(void);
extern void FUN_003812a8(void *);

void FUN_00171f18(void)
{
    if (D_003F786C == 0)
        FUN_003812a8(FUN_00171ea0());
}
