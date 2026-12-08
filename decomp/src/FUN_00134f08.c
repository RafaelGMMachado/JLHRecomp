/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B3478[];
extern void FUN_0011b358(char *);
extern void FUN_0025a200(void *, int);

char *FUN_00134f08(char *self, int a1, int kind, int ref)
{
    FUN_0011b358(self);
    *(char **)(self + 8) = D_003B3478;
    *(char *)(self + 0xC) = kind;
    *(int *)(self + 0x10) = 0;
    FUN_0025a200(self + 0x10, ref);
    return self;
}
