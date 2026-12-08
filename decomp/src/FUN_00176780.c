extern char D_003F7BC0;
extern char D_003F7BC1;
extern char D_003F7BD8;
extern void FUN_001767f8(void);
extern void FUN_0034cb28(void);
asm(".extern D_003F7BC0, 1");
asm(".extern D_003F7BC1, 1");
asm(".extern D_003F7BD8, 1");

void FUN_00176780(void)
{
    FUN_001767f8();
    if (D_003F7BC1 || D_003F7BD8)
        FUN_0034cb28();
    D_003F7BD8 = 0;
    D_003F7BC0 = 0;
    D_003F7BC1 = 0;
}
