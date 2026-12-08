asm(".extern D_003F7D88, 8");
asm(".extern D_003F7DA8, 8");
extern long D_003F7D88;
extern long D_003F7DA8;

void FUN_00181bb8(long *p)
{
    long t = D_003F7D88;
    D_003F7DA8 = t;
    t = *p;
    D_003F7D88 = t;
}
