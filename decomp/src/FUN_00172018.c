struct B { char pad[0x30]; unsigned char b[4]; };
extern struct B D_00576068;

void FUN_00172018(short *o)
{
    o[0] = D_00576068.b[0];
    o[1] = D_00576068.b[1];
    o[2] = D_00576068.b[2];
    o[3] = D_00576068.b[3];
}
