extern int D_003F7B24;
extern void FUN_0017c388(int);
extern void FUN_0017b458(int);
asm(".extern D_003F7B24, 4");

void FUN_00175058(int a)
{
    if (D_003F7B24)
        FUN_0017c388(D_003F7B24);
    FUN_0017b458(a);
    if (D_003F7B24)
        FUN_0017c388(0);
}
