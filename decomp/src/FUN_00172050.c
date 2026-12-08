/* Stores a float and sets its flag. */
extern float D_003F7B00;
extern int D_003F7AFC;
asm(".extern D_003F7B00, 4");
asm(".extern D_003F7AFC, 4");

void FUN_00172050(float x)
{
    D_003F7B00 = x;
    D_003F7AFC = 1;
}
