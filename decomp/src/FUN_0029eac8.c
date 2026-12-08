/* Setter: byte at +0x244. */
struct Obj { char pad[0x244]; char b244; };

void FUN_0029eac8(struct Obj *o, int v)
{
    o->b244 = v;
}
