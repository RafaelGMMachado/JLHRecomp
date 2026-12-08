/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B2040[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_0013d8e0(char *self, int flags)
{
    *(char **)(self + 8) = D_003B2040;
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
