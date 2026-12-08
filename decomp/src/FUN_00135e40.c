/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B3250[];
extern void FUN_0011b358(char *);

char *FUN_00135e40(char *self, float a)
{
    FUN_0011b358(self);
    *(char * *)(self + 8) = D_003B3250;
    *(float *)(self + 0xC) = a;
    return self;
}
