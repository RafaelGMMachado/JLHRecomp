#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Stores a value and calls the update with the embedded data. */
extern void FUN_0016b8c8(char *, char *);

void FUN_0016e968(char *o, int v)
{
    FLD(int, o, 0x758) = v;
    FUN_0016b8c8(o, o + 0xC);
}
