struct Arg { int a0; int a4; int a8; };
extern void FUN_0019d198(char *, void *, int);
extern void *FUN_0019d240(char *);
struct Obj { char pad[0x64]; char b64; };
extern struct Obj *FUN_00184158(void *);

int FUN_00101f88(void *ctx, struct Arg *arg)
{
    char buf[0x110];
    FUN_0019d198(buf, ctx, arg->a4);
    FUN_00184158(FUN_0019d240(buf))->b64 = 0;
    return 0;
}
