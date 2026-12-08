struct R { char b0; unsigned char b1; char pad[0x76]; };
extern struct R D_003A5CE0[];
void FUN_001c0278(int i, int v)
{
    struct R *r = D_003A5CE0 + i;
    r->b1 = (r->b1 & 0xF0) | (v & 0xF);
}
