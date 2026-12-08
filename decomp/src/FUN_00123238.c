/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B2BC0[];
extern void FUN_0011b358(char *);

char *FUN_00123238(char *self, int a1, int a, int b, float x, float y)
{
    FUN_0011b358(self);
    *(char * *)(self + 8) = D_003B2BC0;
    *(float *)(self + 0xC) = x;
    *(float *)(self + 0x10) = y;
    *(int *)(self + 0x14) = a;
    *(int *)(self + 0x18) = 0;
    *(int *)(self + 0x1C) = b;
    return self;
}
