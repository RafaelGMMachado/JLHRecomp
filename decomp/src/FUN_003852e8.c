/* Returns &table[i] for a table of 48-byte elements. */
struct Elem { char pad[48]; };
struct Obj { struct Elem *p; };

struct Elem *FUN_003852e8(struct Obj *o, int i)
{
    return o->p + i;
}
