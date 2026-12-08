/* Stores a mode and a value, returns 1. */
extern int D_003F7418;
extern int D_003F7414;
asm(".extern D_003F7418, 4");
asm(".extern D_003F7414, 4");

int func_0014FEC0(int a, int *b)
{
    D_003F7414 = *b;
    D_003F7418 = 5;
    return 1;
}
