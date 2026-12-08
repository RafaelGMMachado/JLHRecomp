struct T { int a; int b; int c; };
struct O { char p[0x1EC]; struct T t0; struct T t1; };

void FUN_00271660(struct O *o)
{
    struct T *p;
    struct T *q;
    o->t1.a = 0;
    p = &o->t1;
    p->b = 0;
    q = &o->t0;
    p->c = 0;
    o->t0.a = 0;
    q->b = 0;
    q->c = 0;
}
