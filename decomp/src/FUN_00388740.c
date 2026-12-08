/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6E60[];

struct Obj *FUN_00388740(struct Obj *self)
{
    self->vt = D_003B6E60;
    return self;
}
