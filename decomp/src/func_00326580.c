int func_00326580(int a, float *p)
{
    float x = p[1];
    float y = p[2];
    if (x == y) return 0;
    return !(y < x) ? -1 : 1;
}
