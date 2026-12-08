extern int D_003F736C;

void FUN_00203268(char *o)
{
    if (D_003F736C >= *(int *)(o + 0x3C)) {
        int t = *(int *)(o + 0x2C);
        int delta = *(short *)(t + 0x10);
        t = *(int *)(t + 0x14);
        ((void (*)())t)(o + delta);
    }
}
