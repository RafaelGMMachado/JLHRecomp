#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Sets the dividend and updates the ratio. */
void FUN_0016ba20(char *o, int n)
{
    FLD(int, o, 0x514) = n;
    FLD(float, o, 0x520) = (float)n / (float)FLD(int, o, 0x510);
}
