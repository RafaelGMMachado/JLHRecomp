/* Sets a 3x4 float matrix to identity plus a translation. */
struct Vec3 { float x, y, z; };

void FUN_00143508(float *m, struct Vec3 *p)
{
    struct Vec3 t = *p;
    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    m[9] = t.x; m[10] = t.y; m[11] = t.z;
}
