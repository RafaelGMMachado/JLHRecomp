typedef struct H { char p[0xC]; int w; } H;
extern void FUN_00174b78(H **p);
extern void FUN_00174bc8(H **p, char *a, char *b);
extern char D_006C7400[];

void FUN_0025a200(H **p, char *s)
{
    if (*p == 0 || (*p)->w != (int)s) {
        FUN_00174b78(p);
        *p = 0;
        if (s != 0 && ((unsigned)(s + 0xFFF00000) <= 0x7F00000 || (unsigned)(s + 0x90000000) < 0x4001) && s != D_006C7400)
            FUN_00174bc8(p, s + 0x20, s);
    }
}
