/* Clears three ints and a 3-int vector; returns the object. */
struct V3 { int x, y, z; };
struct Obj { int a, b, c; struct V3 v; };

struct Obj *FUN_00166480(struct Obj *o)
{
    struct V3 *v;
    o->a = 0;
    o->b = 0;
    o->c = 0;
    v = &o->v;
    v->x = 0;
    v->y = 0;
    v->z = 0;
    return o;
}
