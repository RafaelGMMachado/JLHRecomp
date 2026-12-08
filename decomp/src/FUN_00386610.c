/* Returns &table[i] for a table of 12-byte elements. */
struct Elem { char pad[12]; };
struct Obj { struct Elem *p; };

struct Elem *FUN_00386610(struct Obj *o, int i)
{
    return o->p + i;
}
