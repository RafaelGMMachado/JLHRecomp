extern volatile int D_003F72E0;
extern int D_003FAAA8;
extern volatile unsigned char D_003F72E4;
asm(".extern D_003F72E0, 4");
asm(".extern D_003FAAA8, 4");
asm(".extern D_003F72E4, 1");
extern void WaitSema(int);

char FUN_00147710(void)
{
    int old = D_003F72E0;
    if (D_003F72E0 == old) {
again:
        WaitSema(D_003FAAA8);
        if (D_003F72E0 == old)
            goto again;
    }
    return D_003F72E4;
}
