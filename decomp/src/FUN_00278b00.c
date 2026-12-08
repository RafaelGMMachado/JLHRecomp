/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDAA0[];
extern void FUN_003941d8(struct Obj *);

struct Obj *FUN_00278b00(struct Obj *self)
{
    FUN_003941d8(self);
    self->vt = D_003BDAA0;
    return self;
}
