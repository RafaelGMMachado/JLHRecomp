asm(".extern D_003F8054, 1");
asm(".extern D_003FAC48, 4");
extern char D_003F8054;
extern int D_003F786C;
extern char D_003F7E90;
extern int D_003FAC48;
extern void FUN_00169c58(int);
extern int FUN_001a6068(void);

void FUN_001a5ff8(int wait)
{
    if (D_003F8054 == 0) {
        if (wait) {
            D_003F8054 = -1;
        again:
            if (FUN_001a6068())
                goto again;
            D_003F786C = 0;
            D_003F7E90 = 0;
            D_003FAC48 = 0;
        } else {
            FUN_00169c58(0);
            D_003F8054 = 1;
        }
    }
}
