struct S { int a; int b; };
struct O { int x0; int x4; char *vt; };
extern int FUN_00380ef8(struct S *);
extern char D_003B7050[];

struct O *FUN_0019d028(struct O *o, struct S *s)
{
    o->x0 = 0;
    o->vt = D_003B7050;
    o->x4 = s->b;
    o->x0 = FUN_00380ef8(s);
    return o;
}
