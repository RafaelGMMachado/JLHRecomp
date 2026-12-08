/* Hypothesis: conditional delete. */
struct O { int x; };
extern void FUN_0017c7e8(struct O *);

void FUN_002063c0(struct O *self, int flags)
{
    if (flags & 1)
        FUN_0017c7e8(self);
}
