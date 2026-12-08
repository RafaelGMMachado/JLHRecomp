/* Hypothesis: float scale by (1 - x). */
struct A { char p[0x14]; float f14; };
struct B { char p[8]; float f8; };

void func_001F38C0(struct A *a, struct B *b)
{
    b->f8 = b->f8 * (1.0f - a->f14);
}
