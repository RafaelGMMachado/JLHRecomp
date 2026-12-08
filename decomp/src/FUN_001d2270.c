extern int FUN_00382ef0(void);
extern void FUN_00137490(int);

void FUN_001d2270(int *p)
{
    int o = *p;
    int t = *(int *)o;
    int delta = *(short *)(t + 0x150);
    int r, e, x;
    t = *(int *)(t + 0x154);
    r = ((int (*)())t)(o + delta);
    e = *(int *)r + 0x20;
    r += *(short *)e;
    x = FUN_00382ef0();
    x = (*(int (**)(int, int))(e + 4))(r, x);
    if (x)
        FUN_00137490(x);
}
