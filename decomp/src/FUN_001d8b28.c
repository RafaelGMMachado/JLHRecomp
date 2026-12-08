extern float D_003F737C;

void FUN_001d8b28(int *p)
{
    int r;
    {
        int o = *p;
        int t = *(int *)o;
        int delta = *(short *)(t + 0x118);
        t = *(int *)(t + 0x11C);
        r = ((int (*)())t)(o + delta);
    }
    {
        int u = *(int *)r;
        int d2 = *(short *)(u + 0x50);
        u = *(int *)(u + 0x54);
        ((void (*)(int, float))u)(r + d2, -D_003F737C / 60.0f);
    }
}
