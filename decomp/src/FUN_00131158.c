/* g++ 2.95 constructor shape (hypothesis): updates the flag byte. */
struct Obj { char pad[8]; char *vt; unsigned char flags; };
extern char D_003B3AF0[];
extern void FUN_0011b358(struct Obj *);

struct Obj *FUN_00131158(struct Obj *self)
{
    FUN_0011b358(self);
    self->vt = D_003B3AF0;
    self->flags = (self->flags | 1) & 0xF1;
    return self;
}
