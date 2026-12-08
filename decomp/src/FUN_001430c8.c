/* Hypothesis: 3x4 matrix, Z rotation from a 16-bit angle with uniform scale, plus translation. */
extern float FUN_00142c98(int);
extern float FUN_00142d50(int);

struct Vec3 { float x, y, z; };

void FUN_001430c8(float *m, struct Vec3 *p, short angle, float k)
{
    struct Vec3 t = *p;
    float c = FUN_00142c98(angle) * k;
    float s = FUN_00142d50(angle) * k;
    m[0] = c; m[1] = s; m[2] = 0.0f;
    m[3] = -s; m[4] = c; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = k;
    m[9] = t.x; m[10] = t.y; m[11] = t.z;
}
