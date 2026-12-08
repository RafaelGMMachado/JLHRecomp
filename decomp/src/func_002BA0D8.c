struct O { char pad[4]; unsigned short s4, s6, s8, sa; char pad2[0xc]; unsigned char b18, b19, b1a, b1b, b1c; };
void func_002BA0D8(struct O *o)
{
    o->s4 = 0x48;
    o->s6 = 0x1E0;
    o->s8 = 0x4000;
    o->sa = 0x1E0;
    o->b18 = 0;
    o->b19 = 0x14;
    o->b1a = 0x64;
    o->b1b = 0;
    o->b1c = 0;
}
