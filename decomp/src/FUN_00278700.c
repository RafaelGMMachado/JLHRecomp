/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDCC0[];
extern void FUN_00395588(struct Obj *);

struct Obj *FUN_00278700(struct Obj *self)
{
    FUN_00395588(self);
    self->vt = D_003BDCC0;
    return self;
}
