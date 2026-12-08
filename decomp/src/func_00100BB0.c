/* %gp_rel only in the delay slot: plain extern, no early .extern (gp-delay-slot). */
struct Arg { int a0; int a4; int a8; };
extern int D_003F75A0;

int func_00100BB0(void *ctx, struct Arg *arg)
{
    if (arg->a4)
        D_003F75A0 = 1;
    else
        D_003F75A0 = 0;
    return 0;
}
