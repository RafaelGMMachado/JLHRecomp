/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDDF8[];
extern void FUN_00395570(struct Obj *);

struct Obj *FUN_00278558(struct Obj *self)
{
    FUN_00395570(self);
    self->vt = D_003BDDF8;
    return self;
}
