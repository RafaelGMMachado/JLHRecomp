#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Sets the divisor (at least 1) and updates the ratio. */
void FUN_0016b9f0(char *o, int n)
{
    if (n == 0)
        n = 1;
    FLD(int, o, 0x510) = n;
    FLD(float, o, 0x520) = (float)FLD(int, o, 0x514) / (float)n;
}
