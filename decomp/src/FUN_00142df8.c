/* 2D dot product of b with (c - a). */
struct Vec2 { float x, y; };

float FUN_00142df8(struct Vec2 *a, struct Vec2 *b, struct Vec2 *c)
{
    return b->x * (c->x - a->x) + b->y * (c->y - a->y);
}
