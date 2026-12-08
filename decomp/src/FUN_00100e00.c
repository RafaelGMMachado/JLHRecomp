/* Script command: build a 0x110-byte context from the argument and forward it. */
struct Arg { int a0; int a4; int a8; };
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d248(void *);
extern void FUN_00176ec0(int);

int FUN_00100e00(void *ctx, struct Arg *arg)
{
    char buf[0x110];

    FUN_0019d198(buf, ctx, arg->a4);
    FUN_00176ec0(FUN_0019d248(buf));
    return 0;
}
