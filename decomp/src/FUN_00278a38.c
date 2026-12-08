/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDB20[];
extern void FUN_003955b8(struct Obj *);

struct Obj *FUN_00278a38(struct Obj *self)
{
    FUN_003955b8(self);
    self->vt = D_003BDB20;
    return self;
}
