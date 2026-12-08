typedef struct V3 { float x, y, z; } V3;

static inline void v3_clear(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* out = m * v + translation (3x4 matrix, row-vector convention); returns out. */
float *FUN_00142640(float *out, float *m, V3 *in)
{
    V3 v;
    v3_clear(&v);
    v = *in;
    out[0] = m[0] * v.x + m[3] * v.y + m[6] * v.z + m[9];
    out[1] = m[1] * v.x + m[4] * v.y + m[7] * v.z + m[10];
    out[2] = m[2] * v.x + m[5] * v.y + m[8] * v.z + m[11];
    return out;
}
