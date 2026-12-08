asm(".extern D_003F6E44, 4");
extern int D_003F6E44;

int FUN_00111728(unsigned char *p)
{
    int r = 0;
    if ((*p & 2) || D_003F6E44)
        r = 1;
    return r;
}
