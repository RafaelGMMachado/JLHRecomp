struct R { char b0; unsigned char b1; char b2; char pad[0x75]; };
extern struct R D_003A5CE0[];

void FUN_001c02a8(int i, char v)
{
    D_003A5CE0[i].b2 = v;
}
