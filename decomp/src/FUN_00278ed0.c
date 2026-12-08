/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BD858[];
extern void FUN_00395600(struct Obj *);

struct Obj *FUN_00278ed0(struct Obj *self)
{
    FUN_00395600(self);
    self->vt = D_003BD858;
    return self;
}
