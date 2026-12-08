struct A { char pad[0xc]; float fc; float f10; };
struct B { char pad[8]; float f8; };

void func_0012E1B8(struct A *a, struct B *b)
{
    b->f8 *= a->f10;
}
