extern float D_003FAE08;
extern float D_003FAE0C;

void FUN_00179800(float *p, float *x, float *y)
{
    float t;

    t = p[0] * 0.25f / 30.0f;
    *x = D_003FAE08 + t;
    *y = D_003FAE0C + p[1] * 0.25f / 30.0f;
}
