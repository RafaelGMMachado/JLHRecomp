struct Obj { int a0; int a4; char *vt; };
extern char D_003B3530[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_00134bf8(struct Obj *self)
{
    FUN_0011b358(self);
    self->vt = D_003B3530;
    return self;
}
