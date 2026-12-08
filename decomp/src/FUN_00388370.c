struct Obj { int a, b, c; void *vt; };
extern char D_003B69F8[];

struct Obj *FUN_00388370(struct Obj *self, struct Obj *src)
{
    int t;
    self->vt = D_003B69F8;
    t = src->a;
    self->a = t;
    t = src->b;
    self->b = t;
    t = src->c;
    self->c = t;
    return self;
}
