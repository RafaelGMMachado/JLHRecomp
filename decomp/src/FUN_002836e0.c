/* g++ 2.95 constructor: base constructor, own vtable at +0x10 and a cleared word. */
struct Obj { char pad[0x10]; void *vt; int x14; };
extern char D_003BF4E8[];
extern void FUN_0027e0d8(struct Obj *);

struct Obj *FUN_002836e0(struct Obj *self)
{
    FUN_0027e0d8(self);
    self->vt = D_003BF4E8;
    self->x14 = 0;
    return self;
}
