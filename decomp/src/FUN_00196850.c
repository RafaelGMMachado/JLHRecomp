struct O { char pad[0xc]; void *vt; };
extern char D_003B7020[];
extern void FUN_0017c7e8(struct O *);

void FUN_00196850(struct O *self, int flags)
{
    self->vt = D_003B7020;
    if (flags & 1)
        FUN_0017c7e8(self);
}
