/* Hypothesis: g++ 2.95 deleting destructor with the vtable pointer at +0x378
   (set own vtable, destroy the member at +0x308, delete if bit 0). */
struct Obj { char pad[0x308]; char member[0x70]; void *vt; };
extern char D_003B7200[];
extern void FUN_001e5e20(void *, int);
extern void FUN_0017c7e8(struct Obj *);

void FUN_0038f0c8(struct Obj *self, int flags)
{
    self->vt = D_003B7200;
    FUN_001e5e20(self->member, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
