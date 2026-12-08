/* Contrast: the int parameter first.  Same registers, same 12 words, but cc1
   now converts +8 ($f13) before +4 ($f12): 4 words differ from the game. */
struct Arg { int a0; int a4; int a8; int ac; };
extern void FUN_00196c40(int, float, float);

int FUN_001034c0(void *ctx, struct Arg *arg)
{
    FUN_00196c40(arg->ac, (float)arg->a4, (float)arg->a8);
    return 0;
}
