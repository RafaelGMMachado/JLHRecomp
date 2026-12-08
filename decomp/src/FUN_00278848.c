/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDC20[];
extern void FUN_003955a0(struct Obj *);

struct Obj *FUN_00278848(struct Obj *self)
{
    FUN_003955a0(self);
    self->vt = D_003BDC20;
    return self;
}
