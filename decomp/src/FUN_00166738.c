/* Appends a pointer to a global list. */
extern int D_003F7850;
extern int D_00575530[];
asm(".extern D_003F7850, 4");

void FUN_00166738(int x)
{
    D_00575530[D_003F7850++] = x;
}
