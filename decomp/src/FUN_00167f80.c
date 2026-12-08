/* Resets the singleton and clears a short. */
extern short D_003F7982;
extern void *FUN_0016a1b0(void);
extern void FUN_0016b448(void *);
asm(".extern D_003F7982, 2");

void FUN_00167f80(void)
{
    FUN_0016b448(FUN_0016a1b0());
    D_003F7982 = 0;
}
