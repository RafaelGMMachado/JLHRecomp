#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Field setter. */
void FUN_0016ba78(char *o, float v)
{
    FLD(float, o, 0x524) = v;
}
