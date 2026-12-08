struct V { float x; float y; float z; };
struct O { int p; struct V v; };

void func_00266058(struct O *o)
{
    struct V f;
    f.x = -1.0f;
    f.y = -1.0f;
    f.z = -1.0f;
    o->v = f;
}
