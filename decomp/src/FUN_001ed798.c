extern char D_003B86C0[];
extern void FUN_0011b3b8(char *, int);
extern void FUN_0017b3b0(char *);
extern unsigned long FUN_00188fc8(int);
extern void FUN_00188fd0(int, unsigned long);
extern void FUN_003849d8(char *, int);

void FUN_001ed798(char *self, int flags)
{
    *(char **)(self + 8) = D_003B86C0;
    FUN_00188fd0(*(int *)(self + 0xC), FUN_00188fc8(*(int *)(self + 0xC)) & ~0x20000000UL);
    FUN_003849d8(self + 0x90, 2);
    FUN_0011b3b8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
