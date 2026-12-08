/* Hypothesis: float add-assign. */
struct A { char p[0x3C]; float f3C; };
struct B { char p[8]; float f8; };

void func_001EE740(struct A *a, struct B *b)
{
    b->f8 = b->f8 + a->f3C;
}
