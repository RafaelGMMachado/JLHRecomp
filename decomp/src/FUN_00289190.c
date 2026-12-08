/* g++ 2.95 constructor: base constructor, own vtable at +0x10, returns `this`. */
struct Obj { char pad[0x10]; void *vt; };
extern char D_003BF268[];
extern void FUN_0027e0d8(struct Obj *);

struct Obj *FUN_00289190(struct Obj *self)
{
    FUN_0027e0d8(self);
    self->vt = D_003BF268;
    return self;
}
