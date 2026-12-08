/* Deleting destructor: reset the vtable, free when bit 0 is set. */
struct Obj { void *vt; };
extern char D_003B6118[];
extern void FUN_0017c7e8(struct Obj *);

void FUN_0015e490(struct Obj *self, int flags)
{
    self->vt = D_003B6118;
    if (flags & 1)
        FUN_0017c7e8(self);
}
