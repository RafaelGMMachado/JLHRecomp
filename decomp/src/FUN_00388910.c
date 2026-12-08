struct Obj { char pad[0x1000]; char buf[0x30]; };
extern void FUN_00388970(struct Obj *);
extern void FUN_00374bec(void *, int, int);

struct Obj *FUN_00388910(struct Obj *self)
{
    FUN_00388970(self);
    FUN_00374bec(self->buf, 0, 0x30);
    return self;
}
