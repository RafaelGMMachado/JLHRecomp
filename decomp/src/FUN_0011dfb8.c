/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003B52D0[];
extern void FUN_0011b3b8(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);
extern void FUN_00174b78(void *);
extern void FUN_001578b8(void *, int);

void FUN_0011dfb8(char *self, int flags)
{
    *(char **)(self + 8) = D_003B52D0;
    FUN_001a4038(*(int *)(self + 0x48));
    FUN_00174b78(self + 0x44);
    FUN_001578b8(self + 0xC, 2);
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
