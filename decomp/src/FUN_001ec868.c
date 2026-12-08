/* Hypothesis: x = x * f(o) + x. */
struct B { char p[8]; float f8; };
extern float FUN_001ec8a8(void *);

void FUN_001ec868(void *a, struct B *b)
{
    float t = b->f8;
    b->f8 = FUN_001ec8a8(a) * t + t;
}
