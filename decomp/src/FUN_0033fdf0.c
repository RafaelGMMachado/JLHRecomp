extern void FUN_00340080(void *);
extern void FUN_0017c7e8(void *);

void FUN_0033fdf0(void *self, int flags)
{
    FUN_00340080(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
