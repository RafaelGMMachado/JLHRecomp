/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B45D0[];
extern void FUN_0011b358(char *);

char *FUN_0012b090(char *self, int a1, int a, long b, float x, float y)
{
    FUN_0011b358(self);
    *(char * *)(self + 8) = D_003B45D0;
    *(float *)(self + 0xC) = x;
    *(float *)(self + 0x10) = y;
    *(int *)(self + 0x14) = a;
    *(long *)(self + 0x18) = b;
    return self;
}
