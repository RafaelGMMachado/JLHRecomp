/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6C28[];

struct Obj *FUN_003884c0(struct Obj *self)
{
    self->vt = D_003B6C28;
    return self;
}
