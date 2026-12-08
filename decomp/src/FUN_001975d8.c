struct O { char pad[0x24]; int x24; char pad1[0x28]; float x50; float x54; int x58; };

void FUN_001975d8(struct O *o, float a, float b, int c)
{
    o->x24 = 3;
    o->x50 = a;
    o->x54 = b;
    o->x58 = c;
    if (c < 0)
        o->x58 = c + 0xFFFE;
}
