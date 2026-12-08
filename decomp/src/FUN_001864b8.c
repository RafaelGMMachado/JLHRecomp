struct S { int a, b; };
extern int FUN_00185af8(int, int, struct S *);
extern int FUN_00185e30(int, int, struct S *, int, int);

int FUN_001864b8(int a, int b, int c, int d)
{
    struct S s;
    int r;

    s.a = 0;
    s.b = 0;
    if (FUN_00185af8(a, b, &s))
        r = FUN_00185e30(a, b, &s, c, d);
    else
        r = 0;
    return r;
}
