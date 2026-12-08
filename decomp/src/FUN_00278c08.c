/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDA20[];
extern void FUN_003955d0(struct Obj *);

struct Obj *FUN_00278c08(struct Obj *self)
{
    FUN_003955d0(self);
    self->vt = D_003BDA20;
    return self;
}
