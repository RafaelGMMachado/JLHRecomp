struct P { float x; float y; };

float FUN_003401a8(struct P *a, struct P *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return dx * dx + dy * dy;
}
