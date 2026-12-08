extern int D_003F7B24;
extern void FUN_0017c388(int);
extern int FUN_0017b4b8(int, int);
asm(".extern D_003F7B24, 4");

int FUN_00174ff0(int a, int b)
{
    int r;

    if (D_003F7B24)
        FUN_0017c388(D_003F7B24);
    r = FUN_0017b4b8(a, b);
    if (D_003F7B24)
        FUN_0017c388(0);
    return r;
}
