/* Constructor: base constructor, then the vtable of this class; returns this. */
struct Obj { char pad[8]; void *vt; };
extern char D_003C3E20[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_0039a9e8(struct Obj *self)
{
    FUN_0011b358(self);
    self->vt = D_003C3E20;
    return self;
}
