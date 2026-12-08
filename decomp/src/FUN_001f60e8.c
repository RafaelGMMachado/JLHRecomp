extern char D_003B8EC8[];
extern void FUN_00174b78(char *);
extern void FUN_0017c7e8(char *);

void FUN_001f60e8(char *self, int flags)
{
    *(char **)(self + 0x30) = D_003B8EC8;
    FUN_00174b78(self);
    if (flags & 1)
        FUN_0017c7e8(self);
}
