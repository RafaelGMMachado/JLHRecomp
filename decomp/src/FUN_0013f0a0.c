/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B1D60[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);

void FUN_0013f0a0(char *self, int flags)
{
    *(char **)(self + 8) = D_003B1D60;
    if (*(int *)(self + 0x28) != -1)
        FUN_001a4038(*(int *)(self + 0x28));
    *(int *)(self + 0x28) = -1;
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
