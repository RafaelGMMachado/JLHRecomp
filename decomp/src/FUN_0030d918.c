extern int FUN_0039d398(void);

int FUN_0030d918(int a, int o)
{
    int t = *(int *)o;
    int delta = *(short *)(t + 0x150);
    int r, e, x;
    t = *(int *)(t + 0x154);
    r = ((int (*)())t)(o + delta);
    e = *(int *)r + 0x20;
    r += *(short *)e;
    x = FUN_0039d398();
    return (*(int (**)(int, int))(e + 4))(r, x) != 0;
}
