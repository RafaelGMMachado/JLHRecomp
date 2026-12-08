/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B4688[];
extern void FUN_0011b358(char *);

char *FUN_0012a510(char *self, float a, float b, float c, float d)
{
    FUN_0011b358(self);
    *(char * *)(self + 8) = D_003B4688;
    *(float *)(self + 0xC) = a;
    *(float *)(self + 0x10) = b;
    *(float *)(self + 0x14) = c;
    *(float *)(self + 0x18) = d;
    return self;
}
