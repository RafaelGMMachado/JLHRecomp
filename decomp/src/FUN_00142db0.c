/* 3D dot product of b with (c - a). */
struct Vec3 { float x, y, z; };

float FUN_00142db0(struct Vec3 *a, struct Vec3 *b, struct Vec3 *c)
{
    return b->x * (c->x - a->x) + b->y * (c->y - a->y) + b->z * (c->z - a->z);
}
