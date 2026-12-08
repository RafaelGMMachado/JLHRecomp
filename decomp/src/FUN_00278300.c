/* Hypothesis: constructor: base constructor, then vtable. */
struct O { char *vt; };
extern char D_003BDF60[];
extern struct O *FUN_003941a8(struct O *);

struct O *FUN_00278300(struct O *o)
{
    FUN_003941a8(o);
    o->vt = D_003BDF60;
    return o;
}
