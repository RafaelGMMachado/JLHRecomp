extern char D_003F8534, D_003F78BF, D_003F7D90;
extern int D_003F7880, D_003F7600, D_003FAC48;
asm(".extern D_003F7880, 4");
extern void FUN_00147c78(int);
extern void FUN_001a5210(void);
extern void FUN_00161cf0(void);
extern void FUN_001a5ff8(int);

void FUN_00165d68(void)
{
    FUN_00147c78(4);
    FUN_001a5210();
    D_003F8534 = 0;
    D_003F78BF = 1;
    D_003F7D90 = 0;
    D_003F7880 = 1;
    FUN_00161cf0();
    D_003F7600 = 1;
    if (D_003FAC48)
        FUN_001a5ff8(1);
}
