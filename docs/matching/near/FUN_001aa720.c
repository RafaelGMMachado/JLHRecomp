struct R { char p[0x14]; unsigned char f14; char q[0x63]; };
extern unsigned char D_003A5CE0[];
unsigned char FUN_001aa720(int *p, int b)
{
    return D_003A5CE0[b * 0xB + *p * 0x78 + 0x14];
}
