/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B26B8[];
extern void FUN_0011b358(char *);

char *FUN_0013a110(char *self, float t)
{
    FUN_0011b358(self);
    *(char **)(self + 8) = D_003B26B8;
    *(float *)(self + 0xC) = 1.0f;
    *(float *)(self + 0x10) = t;
    return self;
}
