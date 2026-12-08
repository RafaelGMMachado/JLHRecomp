struct T { int a; int b; int c; };
struct O { int x0; struct T t0; struct T t1; char p[0xC]; int x28; };

struct O *FUN_0038d040(struct O *o)
{
    struct T *p;
    struct T *q;
    o->t0.a = 0;
    p = &o->t0;
    p->b = 0;
    q = &o->t1;
    p->c = 0;
    o->t1.a = 0;
    q->b = 0;
    q->c = 0;
    o->x28 = 0;
    return o;
}
