/* (int)((float)n * 60.0f / 60.0f); splat shows the cvt.w.s as a .word. */
struct Arg { int a0; int a4; };

int func_001022A8(void *ctx, struct Arg *arg)
{
    return (int)((float)arg->a4 * 60.0f / 60.0f);
}
