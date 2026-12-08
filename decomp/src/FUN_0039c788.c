/* Derived constructor: call the base constructor, set the own vtable (+0x4). */
struct Obj { char pad[0x4]; void *vt; };
extern char D_003C6868[];
extern void FUN_0039c6c8(struct Obj *);

struct Obj *FUN_0039c788(struct Obj *self)
{
    FUN_0039c6c8(self);
    self->vt = D_003C6868;
    return self;
}
