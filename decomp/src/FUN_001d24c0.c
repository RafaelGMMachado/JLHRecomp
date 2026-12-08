extern char D_003D7E40[];
extern void FUN_00380ec0(int, char *);
extern void FUN_00174b78(char *);
extern int FUN_001d2720(char *);

void FUN_001d24c0(char **p)
{
    int o;
    FUN_00380ec0(0x800000, D_003D7E40);
    FUN_00174b78(*p + 0x1B4);
    o = FUN_001d2720(*p + 0x6F8);
    if (o) {
        int t = *(int *)(o + 0x2C);
        int delta = *(short *)(t + 0x10);
        t = *(int *)(t + 0x14);
        ((void (*)())t)(o + delta);
    }
}
