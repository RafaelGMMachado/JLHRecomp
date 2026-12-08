/* Hypothesis: float copy. */
struct A { char p[0x10]; float f10; };
struct B { char p[8]; float f8; };

void func_001F31D8(struct A *a, struct B *b)
{
    b->f8 = a->f10;
}
