typedef struct Sub { char p[0x48]; unsigned char t; } Sub;
typedef struct B { char pad[0x308]; Sub s; char pad2[0x358 - 0x308 - sizeof(Sub)]; float k; } B;
typedef struct R { char pad[4]; signed char v; char pad2[0xB3]; } R;
typedef struct E { char pad[0x368]; int i; } E;
typedef struct A {
    char p0[8];
    int f8;
    B *fc;
    E *f10;
} A;
extern int D_003F7F60;
extern int D_003A9DE8[];
extern char D_003F8990[];
extern R D_006C2D60[];
extern float FUN_001ac028(int a, int b, Sub *c, char *d, int e);

float FUN_0019f790(A *a)
{
    int idx = D_003F7F60;
    float f;
    int tv;
    unsigned lim = 4;
    int alt = a->f8;
    if ((unsigned)(idx - 1) > lim)
        idx = alt;
    tv = D_003A9DE8[idx & 0xFF];
    f = FUN_001ac028(0, a->fc->s.t, &a->fc->s, D_003F8990, tv);
    return f * (((D_006C2D60 + a->f10->i)->v - 1) * a->fc->k) + f;
}
