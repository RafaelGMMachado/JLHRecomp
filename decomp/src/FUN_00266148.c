struct V { int a; int b; int c; };
struct O { int p; struct V v; };

struct V *FUN_00266148(struct V *d, struct O *s)
{
    *d = s->v;
    return d;
}
