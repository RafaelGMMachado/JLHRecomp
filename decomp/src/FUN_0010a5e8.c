/* A signed short field loads with lh. */
struct Obj { char pad[0x64]; short f64; };

int FUN_0010a5e8(struct Obj *o)
{
    return o->f64;
}
