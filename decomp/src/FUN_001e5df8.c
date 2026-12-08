/* Hypothesis: constructor: clears two fields, installs a vtable, returns this. */
struct O { char c0; char p[0x43]; int f44; char q[0xC]; char *vt; };
extern char D_003B8250[];

struct O *FUN_001e5df8(struct O *o)
{
    o->f44 = 0;
    o->vt = D_003B8250;
    o->c0 = 0;
    return o;
}
