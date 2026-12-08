/* g++ 2.95 constructor shape: call the base constructor, set fields and the
   own vtable, and return `this` (daddu $v0,$s0,$zero). */
struct Obj { char pad[8]; void *vt; unsigned char flags; };
extern char D_003B36A0[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_00133328(struct Obj *self)
{
    FUN_0011b358(self);
    self->flags |= 1;
    self->vt = D_003B36A0;
    return self;
}
