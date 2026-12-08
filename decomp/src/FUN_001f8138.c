float FUN_001f8138(int a, int n)
{
    float f;
    if (n <= 0)
        return 0.0f;
    f = (float)((n - 1) >> 1) * 0.55f + 0.55f;
    if (!(n & 1))
        f = -f;
    return f;
}
