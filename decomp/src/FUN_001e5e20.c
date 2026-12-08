/* Hypothesis: deleting destructor: restores the vtable at +0x54, deletes if bit 0 of flags. */
struct O { char p[0x54]; char *vt; };
extern char D_003B8250[];
extern void FUN_0017c7e8(struct O *);

void FUN_001e5e20(struct O *self, int flags)
{
    self->vt = D_003B8250;
    if (flags & 1)
        FUN_0017c7e8(self);
}
