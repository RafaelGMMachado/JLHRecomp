/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B47F8[];
extern void FUN_0011b358(char *);

char *FUN_001297b8(char *self, int a1, int a, int b, int c, int d)
{
    FUN_0011b358(self);
    *(char * *)(self + 8) = D_003B47F8;
    *(int *)(self + 0xC) = a;
    *(int *)(self + 0x10) = b;
    *(int *)(self + 0x14) = c;
    *(int *)(self + 0x18) = 0;
    *(int *)(self + 0x1C) = d;
    return self;
}
