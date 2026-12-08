/* Adds a local-space offset (x, y, z) to the translation row of a 3x4 float matrix. */
void FUN_00142168(float *m, float x, float y, float z)
{
    m[9] += m[0] * x + m[3] * y + m[6] * z;
    m[10] += m[1] * x + m[4] * y + m[7] * z;
    m[11] += m[2] * x + m[5] * y + m[8] * z;
}
