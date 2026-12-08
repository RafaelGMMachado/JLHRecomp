extern int D_003F736C;
extern void FUN_0025a200(char *, int);

void FUN_001df698(char *o, int flags, int a)
{
    if (a) {
        FUN_0025a200(o + 0x148, a);
        *(int *)(o + 0x164) = D_003F736C;
    } else if (flags & 1) {
        *(int *)(o + 0x164) = D_003F736C;
        FUN_0025a200(o + 0x148, 0);
    }
}
