struct Arg { int a0; int a4; int a8; };
extern void FUN_0019d198(char *, void *, int);
extern void *FUN_0019d240(char *);
extern void FUN_001a12b0(void *, int);

int FUN_00103020(void *ctx, struct Arg *arg)
{
    char buf[0x110];
    FUN_0019d198(buf, ctx, arg->a4);
    FUN_001a12b0(FUN_0019d240(buf), 3);
    return 0;
}
