/* Derived constructor: call the base constructor, set the own vtable (+0xC). */
struct Obj { char pad[0xC]; void *vt; };
extern char D_003B7FB8[];
extern void FUN_00388370(struct Obj *, void *);

struct Obj *FUN_00387fd8(struct Obj *self, void *src)
{
    FUN_00388370(self, src);
    self->vt = D_003B7FB8;
    return self;
}
