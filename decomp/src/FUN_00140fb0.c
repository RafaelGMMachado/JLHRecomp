/* Sets a 3x4 float matrix (rotation + translation) to identity. */
void FUN_00140fb0(float *m)
{
    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
}
