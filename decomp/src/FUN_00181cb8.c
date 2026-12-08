asm(".extern D_003F7D9C, 4");
asm(".extern D_003F7DB0, 4");
asm(".extern D_003F7DB4, 4");
extern int D_003F7D9C, D_003F7DB0, D_003F7DB4;
extern void FUN_00182188(void);

void FUN_00181cb8(void)
{
    D_003F7D9C = 100000;
    D_003F7DB0 = 0;
    D_003F7DB4 = 0;
    FUN_00182188();
}
