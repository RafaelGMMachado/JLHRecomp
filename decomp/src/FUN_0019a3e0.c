struct O { int a; int b; int c; int pad; char sub[1]; };
extern void FUN_0038aaa8(void *);

struct O *FUN_0019a3e0(struct O *o)
{
    o->a = 0;
    o->b = 0;
    o->c = 0;
    FUN_0038aaa8(o->sub);
    return o;
}
