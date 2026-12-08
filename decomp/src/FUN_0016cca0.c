#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Bounds-checked setter in an array of 0x98-byte entries. */
struct E { char b[0x98]; };

int FUN_0016cca0(char *o, int v, int i)
{
    if (i < 0 || i >= FLD(int, o, 0xDE4))
        return 0;
    FLD(int, (struct E *)o + i, 0xC04) = v;
    return 1;
}
