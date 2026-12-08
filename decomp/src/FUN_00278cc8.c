/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BD970[];
extern void FUN_003955e8(struct Obj *);

struct Obj *FUN_00278cc8(struct Obj *self)
{
    FUN_003955e8(self);
    self->vt = D_003BD970;
    return self;
}
