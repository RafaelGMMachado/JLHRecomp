extern void FUN_00174b78(void *);
extern void FUN_0017c7e8(void *);
extern char D_003C36A8[];

void FUN_002b7b78(char *self, int flags)
{
    *(char **)self = D_003C36A8;
    FUN_00174b78(self + 4);
    if (flags & 1)
        FUN_0017c7e8(self);
}
