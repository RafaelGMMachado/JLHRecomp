/* Adds 10 to the counter. */
extern int D_003F7B04;
asm(".extern D_003F7B04, 4");

void FUN_00172758(void)
{
    D_003F7B04 += 10;
}
