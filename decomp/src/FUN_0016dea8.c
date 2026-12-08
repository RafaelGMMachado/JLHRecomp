#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Copies a name, frees the old handle and clears it. */
extern void FUN_003756a0(char *, const char *, int);
extern void FUN_0017c7e8(void *);

void FUN_0016dea8(char *o, const char *s)
{
    FUN_003756a0(o + 0x654, s, 0x100);
    o[0x754] = 0;
    FUN_0017c7e8(FLD(void *, o, 0x650));
    FLD(void *, o, 0x650) = 0;
}
