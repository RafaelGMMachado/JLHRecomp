extern float FUN_00326770(float, int);
extern int FUN_00345a88(float);
extern int FUN_0036cf08(int);
extern float FUN_00345798(int);

int FUN_00326838(int a, float *p)
{
    union { float f; int i; } u;
    u.f = FUN_00345798(FUN_0036cf08(FUN_00345a88(FUN_00326770(p[1], *(int *)(p + 2)))));
    return u.i;
}
