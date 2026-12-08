/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B5720[];
extern void FUN_00174b78(void *);
extern void FUN_0017b3b0(void *);

void FUN_0011b3b8(char *self, int flags)
{
    *(char **)(self + 8) = D_003B5720;
    FUN_00174b78(self + 4);
    FUN_00174b78(self);
    if (flags & 1)
        FUN_0017b3b0(self);
}
