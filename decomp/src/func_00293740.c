/* Adds 1/60 (as a float constant) to a float field. */
struct Obj { char pad[0x18]; float f18; };

void func_00293740(struct Obj *o)
{
    o->f18 = o->f18 + 0.016666668f;
}
