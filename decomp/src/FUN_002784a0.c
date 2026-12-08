/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
struct Obj { void *vt; };
extern char D_003BDE80[];
extern void FUN_00395558(struct Obj *);

struct Obj *FUN_002784a0(struct Obj *self)
{
    FUN_00395558(self);
    self->vt = D_003BDE80;
    return self;
}
