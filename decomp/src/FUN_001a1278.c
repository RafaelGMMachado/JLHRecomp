asm(".extern D_003F7F80, 4");
extern float D_003F7F80;
extern float D_003F7F88;
extern int FUN_001a1cb8(int);
extern void FUN_001a2f00(int, float);

void FUN_001a1278(void)
{
    if (FUN_001a1cb8(2) & 0x20)
        FUN_001a2f00(2, D_003F7F88 * D_003F7F80);
}
