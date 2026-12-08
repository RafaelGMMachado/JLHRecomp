extern void FUN_00119140(void *);
extern void FUN_0017c7e8(void *);

void FUN_001183a0(void *self, int flags)
{
    FUN_00119140(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
