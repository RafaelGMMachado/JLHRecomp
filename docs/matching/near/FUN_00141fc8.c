/* Hypothesis: perspective projection matrix. */
void FUN_00141fc8(float *m, float w, float h, float s, float zmin, float zmax, float n, float f)
{
    float k = (zmax - zmin) * f;
    m[0] = s * w;
    m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 0.0f;
    m[5] = s * h;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 0.0f; m[9] = 0.0f;
    m[10] = zmax - k / (f - n);
    m[11] = 1.0f; m[12] = 0.0f; m[13] = 0.0f;
    m[14] = k * n / (f - n);
    m[15] = 0.0f;
}
