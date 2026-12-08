asm(".extern D_003F8451, 1");
asm(".extern D_003F8450, 1");
extern char D_003F8451;
extern char D_003F8450;

int FUN_001b3538(void)
{
    int r = 0;
    if (!D_003F8451) {
        if (D_003F8450)
            r = 1;
    }
    return r;
}
