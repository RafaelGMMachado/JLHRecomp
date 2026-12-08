struct E { int a, b; };
struct O { char pad[0x58]; int lo, hi; int pad2; struct E *tab; };

int FUN_001b4ae0(struct O *o, int a, int b)
{
    int n = b * 100 + a;
    int v;

    if (n < o->lo || o->hi < n)
        return 0;
    v = n - o->lo;
    v = o->tab[v].b;
    return (v + 0x1FFFF) / 0x20000;
}
