/* Deleting destructor: reset the vtable, free when bit 0 is set. */
struct Obj { void *vt; };
extern char D_003BDD88[];
extern void FUN_0017c7e8(struct Obj *);

void FUN_00278658(struct Obj *self, int flags)
{
    self->vt = D_003BDD88;
    if (flags & 1)
        FUN_0017c7e8(self);
}
