/* Deleting-destructor tail: frees self when bit 0 is set. */
extern void FUN_0017c7e8(void *);

void FUN_001578b8(void *self, int flags)
{
    if (flags & 1)
        FUN_0017c7e8(self);
}
