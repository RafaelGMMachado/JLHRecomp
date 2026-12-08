/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6B38[];

struct Obj *FUN_003884f0(struct Obj *self)
{
    self->vt = D_003B6B38;
    return self;
}
