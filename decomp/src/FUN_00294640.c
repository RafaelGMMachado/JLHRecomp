/* Forwards to FUN_00163408 with the float at +8 of the object's +4 member. */
struct In { char pad[8]; float f8; };
struct Obj { char pad[4]; struct In *in; };
extern void FUN_00163408(float, float, int, int, int, int, int, int, int);

void FUN_00294640(struct Obj *o, int p1, int p2, int p3, int p4)
{
    FUN_00163408(o->in->f8, o->in->f8, p2, p1, 0x10000000, 0, p3, p4, 0);
}
