int func_003268F8(int a, float *p)
{
    union { float f; int i; } u;
    float x = p[1];
    if (!(x >= 0.0f))
        x = -x;
    u.f = x;
    return u.i;
}
