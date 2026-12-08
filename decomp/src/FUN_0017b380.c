asm(".extern D_003F7C90, 4");
extern int D_003F7C90;
extern char D_003F7C98[];
extern void FUN_0017c390(int, void *, int);

void FUN_0017b380(int a)
{
    D_003F7C90++;
    FUN_0017c390(a, D_003F7C98, 0);
}
