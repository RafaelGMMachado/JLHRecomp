struct Obj { char pad[0x34]; unsigned f34; };

unsigned FUN_00188c60(struct Obj *o)
{
    o->f34 = o->f34 * 0x19660D + 0x3C6EF35F;
    return o->f34 >> 16;
}
