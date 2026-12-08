struct O { char pad[0x6C]; int f6c; };
extern int D_003F7318;
extern int D_003FAA64;
extern int D_003FAA68;

int FUN_00179858(struct O *o, float f)
{
    if (o->f6c == 0)
        return 0;
    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 0x2EE0)
        return 0;
    return (int)f >= 2;
}
