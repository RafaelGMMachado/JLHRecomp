struct E { int a; int b; char p[0x14]; short c; char q[2]; };
struct O { int x0; char x4; char x5; char pp[2]; struct E e[1]; };

struct O *FUN_0038d0b8(struct O *o)
{
    struct E *p = o->e;
    int i;
    o->x0 = 0;
    i = 0;
    while (i != -1) {
        p->a = 0;
        p->b = 0;
        p->c = 0;
        p++;
        i--;
    }
    o->x5 = 1;
    return o;
}
