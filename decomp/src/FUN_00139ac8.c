/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B2828[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_0019d090(void *, int);

void FUN_00139ac8(char *self, int flags)
{
    *(char **)(self + 8) = D_003B2828;
    FUN_0019d090(self + 0xC, 2);
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
