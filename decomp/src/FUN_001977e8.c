struct O { char pad[0x24]; int x24; char pad1[0x4c]; int x74; int x78; int x7c; };

void FUN_001977e8(struct O *o, int a, int b, int c)
{
    o->x7c = b;
    o->x74 = a;
    o->x78 = c;
    o->x24 = 6;
}
