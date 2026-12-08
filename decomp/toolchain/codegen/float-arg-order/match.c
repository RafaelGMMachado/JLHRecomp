/* Script command: calls FUN_00196c40 with two converted floats and an int.
   EABI puts float arguments in $f12/$f13 and int arguments in $a0.. on their
   own, so the prototype order of float vs int parameters does not move any
   register.  It does change the order of the conversions: cc1 evaluates the
   arguments right to left, and the game converts +4 ($f12) before +8 ($f13),
   which happens only when the int comes last in the prototype. */
struct Arg { int a0; int a4; int a8; int ac; };
extern void FUN_00196c40(float, float, int);

int FUN_001034c0(void *ctx, struct Arg *arg)
{
    FUN_00196c40(arg->a4, arg->a8, arg->ac);
    return 0;
}
