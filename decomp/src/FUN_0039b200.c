/* Constructor shape: store the vtable pointer (+0x4) and return `this`. */
struct Obj { int pad; void *vt; };
extern char D_003C5320[];

struct Obj *FUN_0039b200(struct Obj *self)
{
    self->vt = D_003C5320;
    return self;
}
