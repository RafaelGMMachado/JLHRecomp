struct V { float x, y, z; };
struct S { char pad[0x24]; struct V v; };
struct O { int a; int b; float f; };
extern void FUN_00388c68(void *, struct V *, int, int, int, int, float, float);

void FUN_00197800(struct O *o, struct S *s, float t)
{
    struct V v;
    v.x = s->v.x;
    v.y = s->v.y;
    v.z = s->v.z;
    FUN_00388c68(o, &v, 0, 0, o->a, 1, t, o->f);
}
