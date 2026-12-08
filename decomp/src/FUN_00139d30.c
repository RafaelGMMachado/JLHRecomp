/* Constructor: base constructor, then the vtable of this class; returns this. */
struct Obj { char pad[8]; void *vt; };
extern char D_003B2770[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_00139d30(struct Obj *self)
{
    FUN_0011b358(self);
    self->vt = D_003B2770;
    return self;
}
