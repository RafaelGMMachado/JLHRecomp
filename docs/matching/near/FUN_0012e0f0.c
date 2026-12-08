/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B40C8[];
extern void FUN_0011b358(char *);
extern void FUN_0025a200(char *, int);

char *FUN_0012e0f0(char *self, float x, int a)
{
    FUN_0011b358(self);
    *(int *)(self + 0xC) = 0;
    *(char * *)(self + 8) = D_003B40C8;
    FUN_0025a200(self + 0xC, a);
    *(float *)(self + 0x10) = x;
    return self;
}
