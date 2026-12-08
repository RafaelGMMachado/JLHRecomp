struct R { char p[0x70]; int f70; char q[0x44]; };
extern struct R D_006C2D60[];
int FUN_001ccca8(int i)
{
    return (D_006C2D60 + i)->f70 != 0;
}
