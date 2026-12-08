int func_003263F0(int a, float *p)
{
    union { float f; int i; } u;
    u.f = p[1] / p[2];
    return u.i;
}
