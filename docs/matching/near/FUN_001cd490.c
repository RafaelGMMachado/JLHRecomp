struct R { char p[0xB4]; int fb4; };
extern struct R D_006C2D60[];
int FUN_001cd490(int i)
{
    int *q = &D_006C2D60[i].fb4;
    return *q;
}
