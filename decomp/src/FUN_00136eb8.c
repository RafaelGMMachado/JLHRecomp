struct Obj { int a0; int a4; char *vt; char xc[4]; };
extern char D_003B2EA0[];
extern void FUN_0011b358(struct Obj *);
extern void FUN_00381b98(void *, int);

struct Obj *FUN_00136eb8(struct Obj *self)
{
    FUN_0011b358(self);
    self->vt = D_003B2EA0;
    FUN_00381b98(self->xc, 1);
    return self;
}
