extern char D_003BB890[];
extern void FUN_0019f3d0(char *, int);
extern void FUN_0017b3b0(char *);

void FUN_00245fd8(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003BB890;
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
