/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDB90[];
extern void FUN_003941c0(struct Obj *);

struct Obj *FUN_00278948(struct Obj *self)
{
    FUN_003941c0(self);
    self->vt = D_003BDB90;
    return self;
}
