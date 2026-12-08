struct T { int a; int b; int c; };
struct O { struct T t0; struct T t1; struct T t2; };

struct O *FUN_0039ab58(struct O *o)
{
    struct T *p;
    struct T *q;
    o->t0.a = 0;
    p = &o->t1;
    o->t0.b = 0;
    q = &o->t2;
    o->t0.c = 0;
    o->t1.a = 0;
    p->b = 0;
    p->c = 0;
    o->t2.a = 0;
    q->b = 0;
    q->c = 0;
    return o;
}
