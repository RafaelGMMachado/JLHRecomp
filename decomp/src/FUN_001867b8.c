struct S { int a, b; };
extern int FUN_00185870(int, int, struct S *);
extern int FUN_001862d0(int, int, struct S *, int, int);

int FUN_001867b8(int a, int b, int c)
{
    struct S s;
    int r;

    s.a = 0;
    s.b = 0;
    if (FUN_00185870(a, b, &s))
        r = FUN_001862d0(a, b, &s, c, 0);
    else
        r = 0;
    return r;
}
