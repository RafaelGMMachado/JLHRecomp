struct Obj { char pad[0x14]; int f14; };

void FUN_001d2bd0(struct Obj *o, int v)
{
    o->f14 = v;
}
