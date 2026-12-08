/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B3308[];
extern void FUN_0011b358(char *);
extern int FUN_00188fc8(int);
extern void FUN_00188fd0(int, int);

char *FUN_00135728(char *self, int obj)
{
    FUN_0011b358(self);
    *(char **)(self + 8) = D_003B3308;
    *(int *)(self + 0xC) = 0;
    FUN_00188fd0(obj, FUN_00188fc8(obj) | 0x200);
    *(int *)(self + 0xC) = 0;
    return self;
}
