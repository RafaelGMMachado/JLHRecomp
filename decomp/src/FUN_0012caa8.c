/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B43A8[];
extern void FUN_0011b358(char *);

char *FUN_0012caa8(char *self)
{
    FUN_0011b358(self);
    *(char * *)(self + 8) = D_003B43A8;
    *(int *)(self + 0xC) = 60;
    *(int *)(self + 0x10) = 0;
    *(int *)(self + 0x14) = 0;
    return self;
}
