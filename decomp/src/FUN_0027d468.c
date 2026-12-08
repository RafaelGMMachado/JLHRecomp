struct B { char pad[8]; float f8; };
struct A { char pad[4]; struct B *b; };
struct Obj { char pad[0x58]; struct A *a; };

void FUN_0027d468(struct Obj *o, float v)
{
    struct A *t = o->a;
    t = (struct A *)t->b;
    ((struct B *)t)->f8 = v;
}
