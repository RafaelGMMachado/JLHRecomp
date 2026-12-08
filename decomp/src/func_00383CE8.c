/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B4740[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);

void func_00383CE8(char *self, int flags)
{
    *(char **)(self + 8) = D_003B4740;
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
