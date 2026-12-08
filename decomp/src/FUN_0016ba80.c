#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Field setter. */
void FUN_0016ba80(char *o, int v)
{
    FLD(int, o, 0x51C) = v;
}
