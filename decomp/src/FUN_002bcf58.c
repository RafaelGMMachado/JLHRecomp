/* Deleting destructor: reset the vtable, free when bit 0 is set. */
struct Obj { void *vt; };
extern char D_003C3328[];
extern void FUN_0017c7e8(struct Obj *);

void FUN_002bcf58(struct Obj *self, int flags)
{
    self->vt = D_003C3328;
    if (flags & 1)
        FUN_0017c7e8(self);
}
