/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6BA8[];

struct Obj *FUN_003884d8(struct Obj *self)
{
    self->vt = D_003B6BA8;
    return self;
}
