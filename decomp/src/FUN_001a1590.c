extern char D_00697410[];
extern char D_003D3058[];
extern int FUN_00177090(char *);
extern void FUN_001a13c0(int, char *, int, int, int);

void FUN_001a1590(int a, int b, int c)
{
    int h = FUN_00177090(D_00697410);
    if (h) {
        char *s = D_003D3058;
        if (s)
            FUN_001a13c0(h, s, a, b, c);
    }
}
