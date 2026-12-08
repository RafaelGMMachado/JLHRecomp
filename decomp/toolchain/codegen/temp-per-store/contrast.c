struct P { char p[0xC]; int a; int b; int c; int d; int e; };
struct O { char p[0x144]; struct P *q; };

void FUN_001df700(struct O *o)
{
    o->q->a = 0;
    o->q->b = 0;
    o->q->c = 0;
    o->q->d = 0;
    o->q->e = 0;
}
