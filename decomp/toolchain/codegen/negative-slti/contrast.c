/* `return x < 0;` is turned into a logical shift (srl 31) by the cc1; the game has slti. */
struct Obj { char pad[0x312]; short s312; };

int FUN_00296c18(struct Obj *o)
{
    return o->s312 < 0;
}
