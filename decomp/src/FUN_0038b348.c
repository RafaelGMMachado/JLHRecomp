struct Obj { void *vt; long x; };
extern char D_003B7548[];
extern void FUN_003860d8(struct Obj *);

struct Obj *FUN_0038b348(struct Obj *self)
{
    FUN_003860d8(self);
    self->vt = D_003B7548;
    self->x = 0;
    return self;
}
