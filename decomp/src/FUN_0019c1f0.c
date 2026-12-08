asm(".extern D_003F7F30, 4");
extern int FUN_0031c480(void);
extern int D_003F7F30;

float FUN_0019c1f0(float x)
{
    if (D_003F7F30 != 0)
        return x * FUN_0031c480() * 0.0012562814f;
    return x * FUN_0031c480() * 0.0015625f;
}
