/* Constructor: base constructor, then the vtable of this class; returns this. */
struct Obj { char pad[8]; void *vt; };
extern char D_003B1ED0[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_0013e120(struct Obj *self)
{
    FUN_0011b358(self);
    self->vt = D_003B1ED0;
    return self;
}
