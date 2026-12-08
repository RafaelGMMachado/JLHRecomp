/* g++ 2.95 constructor shape (hypothesis). */
extern char D_003B2828[];
extern void FUN_0011b358(char *);
extern void FUN_0019d028(void *, int);

char *FUN_00139a78(char *self, int a1, int a2)
{
    FUN_0011b358(self);
    *(char **)(self + 8) = D_003B2828;
    FUN_0019d028(self + 0xC, a2);
    *(int *)(self + 0x18) = 0;
    return self;
}
