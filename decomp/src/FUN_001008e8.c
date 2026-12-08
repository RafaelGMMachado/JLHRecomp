/* The int argument goes straight to the FPU (lwc1 + cvt.s.w). */
struct Arg { int a0; int a4; int a8; };
extern void FUN_001b7d38(float);

int FUN_001008e8(void *ctx, struct Arg *arg)
{
    FUN_001b7d38((float)arg->a4);
    return 0;
}
