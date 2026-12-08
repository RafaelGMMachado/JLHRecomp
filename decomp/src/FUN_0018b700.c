extern void FUN_0018b2c0(void *, int, int, int, int, int, int, int, float, float, float, int, int, int, int, int);
struct O { int pad; int a; int b; };

struct O *FUN_0018b700(struct O *o)
{
    o->a = -1;
    o->b = 0;
    FUN_0018b2c0(o, 0, 0, 0, 0, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0, 3, 1, 1, 0);
    return o;
}
