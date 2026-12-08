typedef struct { int state; char pad[0xB4]; } Slot;
extern Slot D_006C2D60[];
typedef struct { char pad[0x368]; int index; } Inner;
extern void FUN_00133c68(Inner *, int, Inner *);

void FUN_001defb8(Inner **p)
{
    Inner *o = *p;
    if (D_006C2D60[o->index].state == 4)
        FUN_00133c68(o, 4, o);
}
