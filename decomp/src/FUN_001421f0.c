/* Scales the 3x3 part of a float matrix. */
void FUN_001421f0(float *m, float s)
{
    m[0] *= s;
    m[1] *= s;
    m[2] *= s;
    m[4] *= s;
    m[5] *= s;
    m[6] *= s;
    m[8] *= s;
    m[9] *= s;
    m[10] *= s;
}
