/* Hypothesis: float multiply-assign. */
struct A { char p[0x34]; float f34; };
struct B { char p[8]; float f8; };

void func_001E6EC0(struct A *a, struct B *b)
{
    b->f8 = b->f8 * a->f34;
}
