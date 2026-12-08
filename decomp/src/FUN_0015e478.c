/* Constructor that only sets the vtable. */
struct Obj { void *vt; };
extern char D_003B6118[];

struct Obj *FUN_0015e478(struct Obj *self)
{
    self->vt = D_003B6118;
    return self;
}
