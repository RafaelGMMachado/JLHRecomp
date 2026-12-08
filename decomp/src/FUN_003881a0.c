/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6AB8[];

struct Obj *FUN_003881a0(struct Obj *self)
{
    self->vt = D_003B6AB8;
    return self;
}
