struct T { int a; int b; int c; };
struct O { int p; struct T t; };

struct O *FUN_002bb130(struct O *o)
{
    struct T *q = &o->t;
    o->t.a = 0;
    q->b = 0;
    q->c = 0;
    return o;
}
