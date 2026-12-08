/* Contrast: a void constructor drops the `daddu $v0,$s0,$zero` (15 words). */
struct Obj { char pad[8]; void *vt; unsigned char flags; };
extern char D_003B3810[];
extern void FUN_0011b358(struct Obj *);

void FUN_001328d8(struct Obj *self)
{
    FUN_0011b358(self);
    self->flags |= 1;
    self->vt = D_003B3810;
}
