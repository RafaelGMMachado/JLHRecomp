/* Contrast: declaring the vtable as a pointer variable loads its contents
   (lui + lw) instead of taking its address (lui + addiu). */
struct Obj { char pad[0x2c]; void *vt; };
extern void *D_003C7990;
extern void *D_003C7BA0;
extern void FUN_00327408(struct Obj *);
extern void FUN_0017c7e8(struct Obj *);

void FUN_00326e38(struct Obj *self, int flags)
{
    self->vt = D_003C7990;
    FUN_00327408(self);
    self->vt = D_003C7BA0;
    if (flags & 1)
        FUN_0017c7e8(self);
}
