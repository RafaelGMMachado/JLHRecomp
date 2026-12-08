/* Constructor shape: store the vtable pointer and return `this`. */
struct Obj { void *vt; };
extern char D_003B7108[];

struct Obj *FUN_0038abc0(struct Obj *self)
{
    self->vt = D_003B7108;
    return self;
}
