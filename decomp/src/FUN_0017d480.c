struct O { char pad[0x24]; int f24; char pad2[0x20]; int f48, f4c, f50; };
extern int D_003F7CD8;
asm(".extern D_003F7CD8, 4");
extern int FUN_0017b478(int, int *);
extern void FlushCache(int);

int FUN_0017d480(struct O *o, int size)
{
    int p;

    if (o->f50 != 0)
        return 0;
    o->f50 = (size + 0xFF) & -0x40;
    p = FUN_0017b478(o->f50, &o->f24);
    o->f4c = p;
    o->f48 = p;
    FlushCache(0);
    return D_003F7CD8;
}
