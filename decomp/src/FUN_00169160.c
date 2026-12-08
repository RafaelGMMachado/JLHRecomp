extern int D_003F75B8;
extern int D_003F7874;
extern char D_003F7890;
extern char D_003F798C;
extern void FUN_0016ba78(void *, float);
asm(".extern D_003F798C, 1");

int FUN_00169160(void *o)
{
    FUN_0016ba78(o, 0.0f);
    D_003F75B8 = 4;
    D_003F7874 = 0;
    D_003F7890 = 0;
    D_003F798C = 0;
    return 1;
}
