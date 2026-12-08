/* Bounds-checked list getter. */
extern int D_003F7850;
extern int D_00575530[];

int FUN_00167240(int i)
{
    if (i < 0 || i >= D_003F7850)
        return 0;
    return D_00575530[i];
}
