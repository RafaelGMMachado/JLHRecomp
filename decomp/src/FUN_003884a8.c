/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6CD0[];

struct Obj *FUN_003884a8(struct Obj *self)
{
    self->vt = D_003B6CD0;
    return self;
}
