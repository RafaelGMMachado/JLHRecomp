/* Tests D_003F731C == 1. */
extern int D_003F731C;
asm(".extern D_003F731C, 4");

int FUN_00148cd8(void)
{
    return D_003F731C == 1;
}
