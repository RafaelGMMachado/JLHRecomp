struct Obj { int a0; int a4; char *vt; };
extern char D_003B4F38[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_00121ef0(struct Obj *self)
{
    FUN_0011b358(self);
    self->vt = D_003B4F38;
    return self;
}
