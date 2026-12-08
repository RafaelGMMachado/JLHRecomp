extern void FUN_001a5bd0(void *);
extern void FUN_0017c7e8(void *);

void FUN_001a5b18(void *self, int flags)
{
    FUN_001a5bd0(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
