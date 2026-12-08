#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Copies a name, clears a field and terminates the name. */
extern void FUN_003756a0(char *, const char *, int);

void FUN_0016ebf8(char *o, const char *s)
{
    FUN_003756a0(o + 0x6B0, s, 0x100);
    o[0x7B0] = 0;
    FLD(int, o, 0x6AC) = 0;
}
