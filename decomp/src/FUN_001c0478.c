struct R { int w; char pad[0x14]; };
extern struct R D_003A9C20[];

int FUN_001c0478(int i)
{
    return D_003A9C20[i].w;
}
