/* Deleting destructor: reset the vtable, free when bit 0 is set. */
struct Obj { void *vt; };
extern char D_003BD970[];
extern void FUN_0017c7e8(struct Obj *);

void FUN_00278d00(struct Obj *self, int flags)
{
    self->vt = D_003BD970;
    if (flags & 1)
        FUN_0017c7e8(self);
}
