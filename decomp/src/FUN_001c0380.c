struct R { char b0; unsigned char b1; unsigned char b2; char pad[0x75]; };
extern struct R D_003A5CE0[];
extern void FUN_001c0278(int, int);

void FUN_001c0380(int i)
{
    struct R *e = D_003A5CE0 + i;
    int c = e->b2;

    if (c != 0xFF) {
        FUN_001c0278(i, c);
        e->b2 = 0xFF;
    }
}
