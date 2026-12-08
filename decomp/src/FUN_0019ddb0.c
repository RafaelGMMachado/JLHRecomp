struct O { char pad[8]; void *vt; };
extern char D_003B7150[];
extern void FUN_0017c7e8(struct O *);

void FUN_0019ddb0(struct O *self, int flags)
{
    self->vt = D_003B7150;
    if (flags & 1)
        FUN_0017c7e8(self);
}
