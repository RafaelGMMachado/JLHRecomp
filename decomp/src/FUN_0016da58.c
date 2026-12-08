#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Packs a colour; alpha from the float at 0x518. */
void FUN_0016da58(char *o, int r, int g, int b)
{
    FLD(int, o, 0xD80) = r | (g << 8) | (b << 16) | ((int)FLD(float, o, 0x518) << 24);
}
