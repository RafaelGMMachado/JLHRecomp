/* Getter: unsigned byte at +0x182. */
struct Obj { char pad[0x182]; unsigned char b182; };

unsigned char FUN_0029d100(struct Obj *o)
{
    return o->b182;
}
