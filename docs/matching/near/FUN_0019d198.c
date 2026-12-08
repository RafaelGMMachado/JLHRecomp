extern int FUN_00325d18(int a, int b, int *out);
extern void FUN_00325e48(int a, unsigned *out);
extern void FUN_003260b0(char *dst, int a, int b);
extern void FUN_003756a0(char *dst, int src, int n);

char *FUN_0019d198(char *dst, int id, int src)
{
    int v;
    unsigned n;
    *dst = 0;
    if (id != 0) {
        if (FUN_00325d18(id, src, &v) != 5) {
            if ((unsigned)(v + 0xFFF00000) > 0x7F00000) {
                if ((unsigned)(v + 0x90000000) > 0x4000)
                    return dst;
            }
            FUN_00325e48(v, &n);
            if (n < 0x100)
                FUN_003260b0(dst, v, 0);
        }
    } else {
        FUN_003756a0(dst, src, 0x100);
    }
    return dst;
}
