asm(".extern D_003F7F30, 4");
extern int FUN_0031c488(void);
extern int D_003F7F30;

float FUN_0019c268(float x)
{
    if (D_003F7F30 != 0)
        return x * FUN_0031c488() * 0.002232143f;
    return x * FUN_0031c488() * 0.0020833334f;
}
