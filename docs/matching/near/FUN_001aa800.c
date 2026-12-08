struct R { int a; int b4; char pad[0x70]; };
extern struct R D_003A5CE0[];
int FUN_001aa800(int i)
{
    int r = (D_003A5CE0 + i)->b4;
    return r;
}
