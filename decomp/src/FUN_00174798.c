/* Clears three ints and two 3-int vectors; returns the object. */
struct V3 { int x, y, z; };
struct Obj { int a, b, c; struct V3 v; struct V3 w; };

struct Obj *FUN_00174798(struct Obj *o)
{
    struct V3 *v;
    struct V3 *w;
    o->a = 0;
    o->b = 0;
    o->c = 0;
    v = &o->v;
    v->x = 0;
    v->y = 0;
    v->z = 0;
    w = &o->w;
    w->x = 0;
    w->y = 0;
    w->z = 0;
    return o;
}
