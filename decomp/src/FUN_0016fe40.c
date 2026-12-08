#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Packs a colour; alpha from the int at 0x514. */
void FUN_0016fe40(char *o, int r, int g, int b)
{
    FLD(int, o, 0x65C) = r | (g << 8) | (b << 16) | (FLD(int, o, 0x514) << 24);
}
