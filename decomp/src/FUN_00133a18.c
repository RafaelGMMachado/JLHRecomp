/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B35E8[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_0018e298(int);

void FUN_00133a18(char *self, int flags)
{
    *(char **)(self + 8) = D_003B35E8;
    FUN_0018e298(*(int *)(self + 0x10));
    FUN_0018e298(*(int *)(self + 0x18));
    FUN_0018e298(*(int *)(self + 0x14));
    FUN_0018e298(*(int *)(self + 0x1C));
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
