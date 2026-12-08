struct S { int a, b, c; };
extern int (*D_003FAF68)(int, struct S *, short, int);

int FUN_001846f0(int a, struct S *p, short c, int d)
{
    struct S s = *p;
    int r = 0;

    if (D_003FAF68)
        r = D_003FAF68(a, &s, c, d);
    return r;
}
