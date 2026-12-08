/* g++ 2.95 constructor: base constructor, a float and the own vtable at +0x10. */
struct Obj { char pad[0xC]; float f; void *vt; };
extern char D_003BF6E8[];
extern void FUN_0027e0d8(struct Obj *);

struct Obj *FUN_0027e1d0(struct Obj *self)
{
    FUN_0027e0d8(self);
    self->vt = D_003BF6E8;
    self->f = 0.25f;
    return self;
}
