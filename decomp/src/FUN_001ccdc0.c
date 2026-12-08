struct B { char pad[0x70]; char *p; char pad2[0x44]; };
extern struct B D_006C2D60[];

void FUN_001ccdc0(int i)
{
    char *p = D_006C2D60[i].p;

    if (p) {
        int t = *(int *)p;
        int delta = *(short *)(t + 0x10);
        t = *(int *)(t + 0x10 + 4);
        ((int (*)())t)(p + delta);
    }
}
