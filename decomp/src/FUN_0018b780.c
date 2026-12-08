extern void FUN_0018b2c0(void *, int, int, int, int, int, int, int, float, float, float, int, int, int, int, int);
struct O { int pad; int a; int b; };

struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l)
{
    o->a = -1;
    o->b = 0;
    FUN_0018b2c0(o, a, b, c, d, e, f, g, x, y, z, h, i, j, k, l);
    return o;
}
