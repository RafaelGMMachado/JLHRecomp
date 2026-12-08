/* Field getter, 0 while paused or in mode 1. */
extern int D_003FBB98;
extern int D_003FABF4;

int FUN_0016ab90(char *o)
{
    if (D_003FBB98 != 0 || D_003FABF4 == 1)
        return 0;
    return *(int *)(o + 0x70);
}
