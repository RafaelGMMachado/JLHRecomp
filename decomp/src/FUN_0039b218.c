/* Derived constructor: call the base constructor, set the own vtable (+0x4). */
struct Obj { char pad[0x4]; void *vt; };
extern char D_003C5358[];
extern void FUN_0039b200(struct Obj *);

struct Obj *FUN_0039b218(struct Obj *self)
{
    FUN_0039b200(self);
    self->vt = D_003C5358;
    return self;
}
