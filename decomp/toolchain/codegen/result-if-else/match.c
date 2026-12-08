struct S { int a, b; };
extern int FUN_001856a0(int, int, struct S *);
extern int FUN_00185e30(int, int, struct S *, int, int);

int FUN_00186448(int a, int b, int c)
{
    struct S s;
    int r;

    s.a = 0;
    s.b = 0;
    if (FUN_001856a0(a, b, &s))
        r = FUN_00185e30(a, b, &s, c, 0);
    else
        r = 0;
    return r;
}
