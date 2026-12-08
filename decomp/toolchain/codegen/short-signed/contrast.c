/* Contrast: unsigned short loads with lhu. */
struct Obj { char pad[0x64]; unsigned short f64; };

int FUN_0010a5e8(struct Obj *o)
{
    return o->f64;
}
