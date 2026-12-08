struct Vec { float x; float y; int z; };
struct Obj { char pad[0x10]; int flags; struct Vec v; };
struct Src { char pad[0x14]; float x; float y; };

void func_0011DAB0(int unused, struct Obj *o)
{
    struct Vec v;
    v.x = *(float *)((char *)o + 0x14);
    v.y = *(float *)((char *)o + 0x18);
    v.z = 0;
    o->flags &= 0x83FFFFFF;
    o->v = v;
}
