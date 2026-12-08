/* Hypothesis: g++ 2.95 deleting destructor with the vtable pointer at +0x2C
   (set own vtable, destroy member/base, restore base vtable, delete if bit 0). */
struct Obj { char pad[0x2c]; void *vt; };
extern char D_003C80C8[];
extern char D_003C7BA0[];
extern void FUN_0033f618(struct Obj *);
extern void FUN_0017c7e8(struct Obj *);

void FUN_0033da78(struct Obj *self, int flags)
{
    self->vt = D_003C80C8;
    FUN_0033f618(self);
    self->vt = D_003C7BA0;
    if (flags & 1)
        FUN_0017c7e8(self);
}
