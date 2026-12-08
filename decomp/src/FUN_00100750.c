/* Argument -1 selects the current default (D_003F85FC). */
struct Arg { int a0; int a4; int a8; };
extern int D_003F85FC;
extern void FUN_001cd4b0(int, int);

int FUN_00100750(void *ctx, struct Arg *arg)
{
    int id = arg->a4;

    if (id == -1)
        id = D_003F85FC;
    FUN_001cd4b0(id, arg->a8 == 0);
    return 0;
}
