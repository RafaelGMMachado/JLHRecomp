typedef struct { char pad[0x70]; int o; char pad2[0x44]; } Slot;
extern Slot D_006C2D60[];

void FUN_001cd518(int i)
{
    int o = D_006C2D60[i].o;
    if (o) {
        int t = *(int *)o;
        int delta = *(short *)(t + 0x28);
        t = *(int *)(t + 0x2C);
        ((void (*)())t)(o + delta);
    }
}
