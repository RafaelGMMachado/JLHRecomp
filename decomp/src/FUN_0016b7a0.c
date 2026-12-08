#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Destructor: restores the vtable and frees on flag 1. */
extern char D_003B6620[];
extern void FUN_0017c7e8(void *);

void FUN_0016b7a0(char *o, int flags)
{
    FLD(void *, o, 0x64C) = D_003B6620;
    if (flags & 1)
        FUN_0017c7e8(o);
}
