asm(".extern D_003F6E40, 4");
extern int D_003F6E40;

int FUN_001116f0(unsigned char *p)
{
    int r = 0;
    if ((*p & 4) || D_003F6E40)
        r = 1;
    return r;
}
