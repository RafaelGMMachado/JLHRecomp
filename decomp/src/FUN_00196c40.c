asm(".extern D_003F7EE0, 4");
extern void *D_003F7EE0;
extern void FUN_0017c7e8(void *);
extern void *FUN_0017c778(int);
extern void *FUN_001969e0(void *, float, float, int);

int FUN_00196c40(int a, float x, float y)
{
    void *p;
    int r;
    if (D_003F7EE0) {
        FUN_0017c7e8(D_003F7EE0);
        D_003F7EE0 = 0;
    }
    p = FUN_001969e0(FUN_0017c778(0x20), x, y, a);
    if (!p)
        r = 0;
    else {
        D_003F7EE0 = p;
        r = 1;
    }
    return r;
}
