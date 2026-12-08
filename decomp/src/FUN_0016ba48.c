#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Stores a float; a small value clears 0x524. */
void FUN_0016ba48(char *o, float x)
{
    FLD(float, o, 0x518) = x;
    if (x <= 0.03f)
        FLD(int, o, 0x524) = 0;
}
