extern char D_003B71C0[];
extern void FUN_0019f5d0(void *);
extern void FUN_00174b78(void *);
extern void FUN_0017b3b0(void *);

void FUN_0019f3d0(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003B71C0;
    FUN_0019f5d0(self);
    FUN_00174b78(self);
    if (flags & 1)
        FUN_0017b3b0(self);
}
