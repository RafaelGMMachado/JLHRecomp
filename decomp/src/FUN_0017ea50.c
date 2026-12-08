asm(".extern D_003F7D28, 4");
asm(".extern D_003F7D2C, 4");
asm(".extern D_003F7D30, 4");
asm(".extern D_003F7D34, 4");
asm(".extern D_003F7D38, 4");
asm(".extern D_003F7D20, 4");
extern int D_003F7D28, D_003F7D30, D_003F7D20;
extern void *D_003F7D2C;
extern float D_003F7D34, D_003F7D38;
extern char D_003A5770[];

void FUN_0017ea50(void)
{
    D_003F7D28 = 0;
    D_003F7D2C = D_003A5770;
    D_003F7D38 = D_003F7D34;
    D_003F7D30 = 0;
    D_003F7D20 = 0;
}
