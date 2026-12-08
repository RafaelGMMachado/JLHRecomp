/* Constructor-like: stores a vtable pointer and returns this. */
struct O { char *vt; };
extern char D_003B7578[];

struct O *FUN_001aa2e0(struct O *o)
{
    o->vt = D_003B7578;
    return o;
}
