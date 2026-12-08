/* Derived constructor: call the base constructor, set the own vtable (+0x4). */
struct Obj { char pad[0x4]; void *vt; };
extern char D_003C5BF0[];
extern void FUN_0039bea8(struct Obj *);

struct Obj *FUN_0039bd20(struct Obj *self)
{
    FUN_0039bea8(self);
    self->vt = D_003C5BF0;
    return self;
}
