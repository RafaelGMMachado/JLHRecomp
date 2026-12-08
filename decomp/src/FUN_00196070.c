asm(".extern D_003F7EB8, 4");
extern void *D_003F7EB8;
extern int FUN_00194b60(void *, int, int, int, int);

int FUN_00196070(int a, int b, unsigned short c, unsigned char d)
{
    int r;
    if (!D_003F7EB8)
        r = 1;
    else
        r = FUN_00194b60(D_003F7EB8, a, b, c, d);
    return r;
}
