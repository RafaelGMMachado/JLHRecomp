/* Stores a float and passes it to two channels. */
extern float D_003F7F7C;
extern void FUN_001a2f00(int, float);

void FUN_00166348(float x)
{
    D_003F7F7C = x;
    FUN_001a2f00(1, x);
    FUN_001a2f00(0, x);
}
