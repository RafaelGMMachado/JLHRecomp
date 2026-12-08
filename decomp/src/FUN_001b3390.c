asm(".extern D_003F8454, 4");
asm(".extern D_003F8458, 4");
extern int D_003F8454;
extern int D_003F8458;
extern int D_003FB11C;
extern char D_003D5628[];
extern void FUN_0017b458(int);
extern int FUN_0017b478(int, char *);

void FUN_001b3390(void)
{
    int p, q;

    if (D_003F8454)
        FUN_0017b458(D_003F8454);
    p = FUN_0017b478(0x500100, D_003D5628);
    q = (p + 0x7F) & -0x80;
    D_003F8454 = p;
    D_003F8458 = q;
    D_003FB11C = q + 0x70;
}
