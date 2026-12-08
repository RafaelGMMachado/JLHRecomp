extern char D_003B60F0[];
extern void FUN_003860d8(void *);
struct S { char *vt; int a, b, c, d; };

struct S *FUN_0015e650(struct S *self)
{
    FUN_003860d8(self);
    self->vt = D_003B60F0;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    return self;
}
