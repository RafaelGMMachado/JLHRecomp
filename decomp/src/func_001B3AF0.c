struct P { char p[0x80]; int v; };
struct O { char p[0x58]; struct P *q; };

void func_001B3AF0(struct O *o, int x)
{
    struct P *q = o->q;
    if (q) {
        if (x)
            q->v = 0;
        else
            q->v = -1;
    }
}
