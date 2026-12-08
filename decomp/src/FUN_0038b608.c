struct Obj { void *vt; int x; };
extern char D_003B74E8[];
extern void FUN_003860d8(struct Obj *);

struct Obj *FUN_0038b608(struct Obj *self)
{
    FUN_003860d8(self);
    self->vt = D_003B74E8;
    self->x = 0;
    return self;
}
