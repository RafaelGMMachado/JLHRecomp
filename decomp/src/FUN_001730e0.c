extern void FUN_001730a8(void *);
extern void FUN_0017c7e8(void *);

void FUN_001730e0(void *self, int flags)
{
    FUN_001730a8(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
