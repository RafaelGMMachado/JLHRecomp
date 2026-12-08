/* Hypothesis: flag getter. */
asm(".extern D_003F8C3C, 4");
extern int D_003F8C3C;

int FUN_0021a938(void)
{
    return D_003F8C3C != 0;
}
