extern char D_003B9A10[];
extern void FUN_0019f3d0(char *, int);
extern void FUN_0017b3b0(char *);

void FUN_00217308(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003B9A10;
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
