/* Hypothesis: copy of two ints. A single temp reused for both words is a permuter
   find: it gives the game's $v1/$v1 allocation. */
struct O { int a; int b; };

struct O *FUN_001a7560(struct O *o, struct O *s)
{
    int t = s->a;
    o->a = t;
    t = s->b;
    o->b = t;
    return o;
}
