struct O { char pad[8]; void *vt; };
extern char D_003B7050[];
extern void FUN_0017c7e8(struct O *);

void FUN_0019d090(struct O *self, int flags)
{
    self->vt = D_003B7050;
    if (flags & 1)
        FUN_0017c7e8(self);
}
