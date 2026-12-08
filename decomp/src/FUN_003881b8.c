/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B6A30[];

struct Obj *FUN_003881b8(struct Obj *self)
{
    self->vt = D_003B6A30;
    return self;
}
