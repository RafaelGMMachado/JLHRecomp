/* Derived constructor: call the base constructor, set the own vtable (+0x4). */
struct Obj { char pad[0x4]; void *vt; };
extern char D_003C5C28[];
extern void FUN_0039bea8(struct Obj *);

struct Obj *FUN_0039bce8(struct Obj *self)
{
    FUN_0039bea8(self);
    self->vt = D_003C5C28;
    return self;
}
