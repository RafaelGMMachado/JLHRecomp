/* Scales the 3x3 part of a float matrix. */
void FUN_00142388(float *m, float x, float y, float z)
{
    m[0] *= x;
    m[1] *= x;
    m[2] *= x;
    m[3] *= y;
    m[4] *= y;
    m[5] *= y;
    m[6] *= z;
    m[7] *= z;
    m[8] *= z;
}
