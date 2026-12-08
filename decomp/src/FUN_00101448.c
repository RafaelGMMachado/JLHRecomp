struct Arg { int a0; int a4; int a8; };
extern void FUN_00169c58(int);

int FUN_00101448(void *ctx, struct Arg *arg)
{
    FUN_00169c58(arg->a4);
    return 0;
}
