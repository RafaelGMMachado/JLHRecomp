/* Initialises an entry; returns it. */
struct E { int id; int a; int b; };

struct E *FUN_00177078(struct E *e, int a, int b)
{
    e->a = a;
    e->b = b;
    e->id = -1;
    return e;
}
