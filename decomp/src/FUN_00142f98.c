/* Hypothesis: 3x3 rotation matrix from a 16-bit angle. */
extern float FUN_00142c98(int);
extern float FUN_00142d50(int);

void FUN_00142f98(float *m, short angle)
{
    float c = FUN_00142c98(angle);
    float s = FUN_00142d50(angle);
    m[0] = c; m[1] = s; m[2] = 0.0f;
    m[3] = -s; m[4] = c; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
}
