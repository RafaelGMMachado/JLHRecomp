struct Obj { void *vt; };
extern char D_003BD6E8[];
extern void FUN_00188710(struct Obj *, int);

struct Obj *FUN_00278fa0(struct Obj *self)
{
    FUN_00188710(self, 0);
    self->vt = D_003BD6E8;
    return self;
}
