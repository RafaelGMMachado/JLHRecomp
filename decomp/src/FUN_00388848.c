/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6D48[];

struct Obj *FUN_00388848(struct Obj *self)
{
    self->vt = D_003B6D48;
    return self;
}
