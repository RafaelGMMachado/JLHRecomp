/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BD8E0[];
extern void FUN_003941f0(struct Obj *);

struct Obj *FUN_00278dd8(struct Obj *self)
{
    FUN_003941f0(self);
    self->vt = D_003BD8E0;
    return self;
}
