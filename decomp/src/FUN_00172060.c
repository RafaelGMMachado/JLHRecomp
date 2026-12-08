/* Resets the counter, sets the scale to 1 and marks it. */
extern int D_003F7B04;
extern int D_003F7AF8;
extern void FUN_00172dc0(float);
asm(".extern D_003F7B04, 4");
asm(".extern D_003F7AF8, 4");

void FUN_00172060(void)
{
    D_003F7B04 = 0;
    FUN_00172dc0(1.0f);
    D_003F7AF8 = 1;
}
