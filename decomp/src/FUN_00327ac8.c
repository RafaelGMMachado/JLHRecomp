struct O { int a; short b; char p0[2]; long c; int d; int e; char p1[0x10]; int f; char * g; };
extern char D_003C7BA0[];

struct O *FUN_00327ac8(struct O *o, int a, short b)
{
    o->a = a;
    o->g = D_003C7BA0;
    o->b = b;
    o->c = 0;
    o->e = 0;
    o->d = 0;
    o->f = 0;
    return o;
}
