/* Script command: build a 0x110-byte context from the argument and forward it. */
struct Arg { int a0; int a4; int a8; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern void FUN_0019d6b0(int);

int FUN_001021e8(void *ctx, struct Arg *arg)
{
    char buf[0x110];

    FUN_0019d198(buf, ctx, arg->a4);
    FUN_0019d6b0(FUN_0019d240(buf));
    return 0;
}
