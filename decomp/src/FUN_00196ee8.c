extern void FUN_00199f00(void *, void *);
extern void FUN_0017c7e8(void *);

void FUN_00196ee8(char *o, int flags)
{
    FUN_00199f00(o, o + 0x14);
    if (flags & 1)
        FUN_0017c7e8(o);
}
