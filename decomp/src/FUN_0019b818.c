extern int FUN_00375d50(int, char *, int *, int *);
extern char D_003F7F18[];
extern unsigned short D_003FB01C;

int FUN_0019b818(int x)
{
    int a, b;

    a = -1;
    b = -1;
    if (FUN_00375d50(x, D_003F7F18, &a, &b) != 2)
        return 0;
    if (a == 7)
        a = 6;
    return ((D_003FB01C >> a) ^ 1) & 1;
}
