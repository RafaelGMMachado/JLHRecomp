struct R { char b0; unsigned char b1; unsigned char b2; char pad[0x75]; };
extern struct R D_003A5CE0[];
extern int FUN_001c0338(int, unsigned char);

void FUN_001c02c8(int i, unsigned char bit)
{
    if (bit && !FUN_001c0338(i, bit)) {
        (D_003A5CE0 + i)->b1 |= 1 << (bit + 4);
    }
}
