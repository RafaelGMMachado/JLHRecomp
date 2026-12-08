/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B2F70[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_0018e298(int);

void FUN_00136a18(char *self, int flags)
{
    *(char **)(self + 8) = D_003B2F70;
    FUN_0018e298(*(int *)(self + 0x10));
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
