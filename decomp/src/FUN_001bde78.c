struct A { int x; int y; char c; char d; };
struct B { int x; int y; int z; };
struct O { char p0[8]; struct A a; char p1[0x24]; struct B b; };
struct O *FUN_001bde78(struct O *o)
{
    struct A *a = &o->a;
    struct B *b = &o->b;
    o->a.x = 0;
    a->y = 0;
    o->b.x = 0;
    b->y = 0;
    b->z = 0;
    a->c = 0;
    a->d = 0;
    return o;
}
