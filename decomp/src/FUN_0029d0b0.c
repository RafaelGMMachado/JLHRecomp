/* Getter: signed halfword at +0x180. */
struct Obj { char pad[0x180]; short s180; };

short FUN_0029d0b0(struct Obj *o)
{
    return o->s180;
}
