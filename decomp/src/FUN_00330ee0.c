extern void FUN_00330f28(void *);
extern void FUN_0017c7e8(void *);

void FUN_00330ee0(void *self, int flags)
{
    FUN_00330f28(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
