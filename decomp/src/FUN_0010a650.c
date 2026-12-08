/* Plain `char` is signed in this cc1: the getter loads with lb. */
struct Obj { char pad[0xf1]; char f1; };

int FUN_0010a650(struct Obj *o)
{
    return o->f1;
}
