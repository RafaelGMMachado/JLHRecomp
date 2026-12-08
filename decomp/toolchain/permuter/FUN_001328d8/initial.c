struct Obj { char pad[8]; void *vt; unsigned char flags; };
extern char D_003B3810[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_001328d8(struct Obj *self)
{
    char *vt = D_003B3810;
    FUN_0011b358(self);
    self->flags |= 1;
    self->vt = vt;
    return self;
}
