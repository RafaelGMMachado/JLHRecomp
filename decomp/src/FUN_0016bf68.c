#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Field setter. */
void FUN_0016bf68(char *o, int v)
{
    FLD(int, o, 0x650) = v;
}
