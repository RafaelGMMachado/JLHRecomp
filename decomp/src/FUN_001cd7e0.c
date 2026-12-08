typedef struct { int state; char pad[0xB4]; } Slot;
extern Slot D_006C2D60[];
typedef struct { char pad[0x368]; int index; char pad2[0x9B]; unsigned char flags; } Obj;
extern int D_003FABF8;
extern int FUN_001ccca8(int);
extern void FUN_00109f38(int, int);

void FUN_001cd7e0(Obj *o)
{
    if (FUN_001ccca8(o->index) == 0 && (o->flags & 1)) {
        Slot *s = &D_006C2D60[o->index];
        if (s->state != 2)
            FUN_00109f38(D_003FABF8, 2);
    }
}
