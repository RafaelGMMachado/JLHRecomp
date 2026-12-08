struct V3 { int x, y, z; };
struct V4 { int x, y, z, w; };
struct O { int p0; struct V3 a; struct V3 b; struct V4 c; struct V4 d; };
static __inline__ void i3(struct V3 *v) { v->x = 0; v->y = 0; v->z = 0; }
static __inline__ void i4(struct V4 *v) { v->x = 0; v->y = 0; v->z = 0; v->w = 0; }
struct O *FUN_00104d68(struct O *o)
{
    i3(&o->a);
    i3(&o->b);
    i4(&o->c);
    i4(&o->d);
    return o;
}
