/* True when either of two flag bytes is set. The game branches twice (second test with nop
   in the delay slot) and merges with daddu; a nested if with r = 1 gives sltu instead. */
asm(".extern D_003F8451, 1");
asm(".extern D_003F8450, 1");
extern char D_003F8451;
extern char D_003F8450;

int FUN_001b3538(void)
{
    return D_003F8451 || D_003F8450;
}
