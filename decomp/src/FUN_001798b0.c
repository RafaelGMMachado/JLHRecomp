/* Clears two words; returns the object. */
struct P { int a, b; };

struct P *FUN_001798b0(struct P *p)
{
    p->a = 0;
    p->b = 0;
    return p;
}
