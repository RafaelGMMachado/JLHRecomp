/* Clears three words and returns the object. */
struct Obj { int a, b, c; };

struct Obj *FUN_0038b038(struct Obj *o)
{
    o->a = 0;
    o->b = 0;
    o->c = 0;
    return o;
}
