#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Field setter. */
void FUN_0016ec30(char *o, int v)
{
    FLD(int, o, 0x7C0) = v;
}
