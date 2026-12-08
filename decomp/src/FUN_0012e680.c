/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B3E88[];
extern void FUN_0012e290(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_0012e680(char *self, int flags)
{
    *(char **)(self + 8) = D_003B3E88;
    FUN_0012e290(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
