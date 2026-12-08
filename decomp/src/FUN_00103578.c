struct Arg { int a0; int a4; int a8; int ac; };
extern short D_003F75F4;
extern int FUN_001633b0(void);

int FUN_00103578(void *ctx, struct Arg *arg)
{
    if (arg->a4)
        return D_003F75F4 > 0;
    return FUN_001633b0();
}
