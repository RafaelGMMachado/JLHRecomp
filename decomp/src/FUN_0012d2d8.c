/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B42F0[];
extern void FUN_0011b358(char *);
extern int D_003F736C;

char *FUN_0012d2d8(char *self, int a1, int a)
{
    int t;
    FUN_0011b358(self);
    t = (int)D_003B42F0;
    *(int *)(self + 8) = t;
    t = D_003F736C;
    *(int *)(self + 0xC) = t;
    *(int *)(self + 0x10) = a;
    return self;
}
