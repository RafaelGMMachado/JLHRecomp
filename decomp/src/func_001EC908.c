/* Hypothesis: float add-assign. */
struct A { char p[0x388]; float f388; };
struct B { char p[8]; float f8; };

void func_001EC908(struct A *a, struct B *b)
{
    b->f8 = b->f8 + a->f388;
}
