/* True when either flag is set. */
extern char D_003F7BC0;
extern char D_003F7BC1;
asm(".extern D_003F7BC0, 1");
asm(".extern D_003F7BC1, 1");

int FUN_001767c8(void)
{
    int r = 0;
    if (D_003F7BC0 || D_003F7BC1)
        r = 1;
    return r;
}
