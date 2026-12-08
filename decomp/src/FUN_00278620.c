/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDD88[];
extern void FUN_00394d90(struct Obj *);

struct Obj *FUN_00278620(struct Obj *self)
{
    FUN_00394d90(self);
    self->vt = D_003BDD88;
    return self;
}
