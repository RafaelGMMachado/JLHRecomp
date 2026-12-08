/* Contrast: `0.25` is a double; the EE has no double FPU, so cc1 calls
   the soft-float conversion and multiply helpers. */
extern float D_003F7D34;
extern float D_003F7D38;
asm(".extern D_003F7D34, 4");
asm(".extern D_003F7D38, 4");

void FUN_0017ea30(float x)
{
    x = x * 0.25;
    D_003F7D34 = x;
    D_003F7D38 = x;
}
