/* Table lookup indexed by a 1-based global. */
extern int D_003F7604;
extern float D_003CE7B8[];
asm(".extern D_003F7604, 4");

float FUN_00166390(void)
{
    return D_003CE7B8[D_003F7604 - 1];
}
