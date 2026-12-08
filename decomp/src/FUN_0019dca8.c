struct E { int a; int b; } __attribute__((packed));
extern struct E D_006EA400[];
asm(".extern D_003F7F44, 4");
extern int D_003F7F44;

int FUN_0019dca8(int r, int a, int b)
{
    D_006EA400[D_003F7F44].a = a;
    D_006EA400[D_003F7F44].b = b;
    D_003F7F44++;
    D_006EA400[D_003F7F44].a = 0;
    D_006EA400[D_003F7F44].b = 0;
    return r;
}
