struct R { char b0; unsigned char b1; char b2; char pad[0x75]; };
extern struct R D_003A5CE0[];

int FUN_001c0210(int i)
{
    return (D_003A5CE0 + i)->b1 & 0xF;
}
