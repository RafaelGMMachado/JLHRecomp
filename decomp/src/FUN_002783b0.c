/* Hypothesis: constructor: base constructor, then vtable. */
struct O { char *vt; };
extern char D_003BDEE8[];
extern struct O *FUN_00395618(struct O *);

struct O *FUN_002783b0(struct O *o)
{
    FUN_00395618(o);
    o->vt = D_003BDEE8;
    return o;
}
