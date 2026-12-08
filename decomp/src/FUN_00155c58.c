/* Clears two 3-int vectors; returns the object. */
struct V3 { int x, y, z; };
struct Obj { struct V3 a; struct V3 b; };

struct Obj *FUN_00155c58(struct Obj *o)
{
    struct V3 *v;
    o->a.x = 0;
    o->a.y = 0;
    o->a.z = 0;
    v = &o->b;
    v->x = 0;
    v->y = 0;
    v->z = 0;
    return o;
}
