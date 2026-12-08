/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B2C78[];
extern void FUN_0011b358(char *);

char *FUN_00122fd0(char *self, int a1, int a, int b)
{
    FUN_0011b358(self);
    *(char * *)(self + 8) = D_003B2C78;
    *(int *)(self + 0xC) = a;
    *(int *)(self + 0x10) = b;
    *(int *)(self + 0x14) = 0;
    return self;
}
