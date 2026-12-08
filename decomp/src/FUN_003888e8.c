struct T { int a; int b; int c; };
struct O { int a, b, c; struct T t; };

struct O *FUN_003888e8(struct O *o)
{
    struct T *q;
    o->a = 0;
    o->b = 0;
    o->c = 0;
    q = &o->t;
    o->t.a = 0;
    q->b = 0;
    q->c = 0;
    return o;
}
