extern int FUN_00345a88(float);
extern int FUN_0036cd30(int);
extern float FUN_00345798(int);

int FUN_00326438(int a, float *p)
{
    union { float f; int i; } u;
    float x = p[1];
    u.f = x - FUN_00345798(FUN_0036cd30(FUN_00345a88(x)));
    return u.i;
}
