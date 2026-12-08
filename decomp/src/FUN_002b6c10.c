/* Deleting destructor: reset the vtable, free when bit 0 is set. */
struct Obj { void *vt; };
extern char D_003C3710[];
extern void FUN_0017c7e8(struct Obj *);

void FUN_002b6c10(struct Obj *self, int flags)
{
    self->vt = D_003C3710;
    if (flags & 1)
        FUN_0017c7e8(self);
}
