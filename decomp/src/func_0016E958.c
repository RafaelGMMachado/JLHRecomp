#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Field setter that reports success. */
int func_0016E958(char *o, int v)
{
    FLD(int, o, 0x534) = v;
    return 1;
}
