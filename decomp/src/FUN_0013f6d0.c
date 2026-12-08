/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B1BF0[];
extern void FUN_0011b358(char *);

char *FUN_0013f6d0(char *self, int a1, int value)
{
    FUN_0011b358(self);
    *(char **)(self + 8) = D_003B1BF0;
    *(int *)(self + 0xC) = value;
    return self;
}
