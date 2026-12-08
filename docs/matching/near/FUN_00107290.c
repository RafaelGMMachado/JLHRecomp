struct P { char pad[0x14]; int z; };
struct O { char pad[4]; char i; char n; char p1[6]; struct P *slot; char p2[0x18 - 0x10 + 0x8 - 0x8 + 0x0]; };

void FUN_00107290(char *o)
{
    int i = o[4];
    if (i < o[5]) {
        short *s = (short *)(o + 0x24 + i * 0x20);
        do {
            struct P **q = (struct P **)(o + 0xC + i * 0x20);
            if (*q != 0) {
                *s = 0;
                (*q)->z = 0;
                *q = 0;
            }
            i++;
            s += 16;
        } while (i < o[5]);
    }
}
