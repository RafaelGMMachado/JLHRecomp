struct B { char pad[0x70]; char *p; char pad2[0x44]; };
extern struct B D_006C2D60[];

int FUN_001cd4d0(int i)
{
    char *p = D_006C2D60[i].p;

    if (p) {
        int t = *(int *)p;
        int delta = *(short *)(t + 0x30);
        t = *(int *)(t + 0x30 + 4);
        return ((int (*)())t)(p + delta);
    }
    return -1;
}
