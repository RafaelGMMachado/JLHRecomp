/* Sets a word field to 1. */
struct Obj { char pad[0x14]; int x14; };

void func_00290898(struct Obj *o)
{
    o->x14 = 1;
}
