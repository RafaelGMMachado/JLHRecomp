asm(".extern D_003F7FAC, 4");
struct E { short a; short b; int c; };
extern struct E D_00699CC0[];
extern int D_003F7FAC;

void FUN_001a0c90(int a, int b, int c)
{
    int n = D_003F7FAC;
    if (n < 0x200) {
        D_00699CC0[n].a = a;
        D_00699CC0[n].b = b;
        D_00699CC0[n].c = c;
        D_003F7FAC = n + 1;
    }
}
